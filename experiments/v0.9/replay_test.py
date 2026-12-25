"""Independent least-squares check for the four closed-loop studies."""
from pathlib import Path
import csv, json, sys
import numpy as np

HERE = Path(__file__).resolve().parent
files = sorted((HERE/'exports').glob('*.json'))
assert len(files) == 4
rows = []
for path in files:
    study = json.loads(path.read_text(encoding='utf8'))
    pairs = [(int(s[1])-1, int(s[-1])-1) for s in study['pairs']]
    incidence = np.array([np.eye(6)[a]-np.eye(6)[b] for a,b in pairs])
    scale = 10 / np.array([10]*4+[5.1]*2)
    targets = np.array(study['targets'])
    active = targets > 0
    assert active.sum() == 6 and study['tolerance'] == 10
    frames = study['frames']
    volts = np.array([f['adc'] for f in frames])
    assert volts.shape == (20,6,6)
    profile = study['profile']
    if 'frames' in profile:
        empty = np.array([f['adc'] for f in profile['frames']])
        assert len(empty)==10
        np.testing.assert_equal(np.median(empty,axis=0).diagonal(),profile['counts'])

    def fit(v, counts):
        # Solve the 36 current balances directly, without normal equations.
        drops = v @ incidence.T
        design = (drops[:,None,:]*incidence.T).reshape(36,15)
        rhs = ((2*np.diag(counts)-2*v)*scale).ravel()
        g,_,rank,_ = np.linalg.lstsq(design,rhs,rcond=None)
        assert rank==15 and abs(design@g-rhs).max()<=65
        assert min(g)>=-.15 and max(g)<=10 and not any(.1<=x<10/47 for x in g)
        np.testing.assert_equal(g>=10/47,active)
        return 10/g[active]

    def summarize(key, values, saved):
        v = np.asarray(values)
        err = abs(v/targets[active]-1)*100
        assert err.max() <= 10
        sd = v.std(axis=0,ddof=1)*1000
        if saved:
            np.testing.assert_allclose(sd,[r['sdOhm'] for r in saved['rows']])
            np.testing.assert_allclose(err.mean(),saved.get('deviationPct',saved.get('meanAbsolutePercent')))
        for i,pair in enumerate(np.array(study['pairs'])[active]):
            rows.append([path.stem,key,len(v),pair,targets[active][i],v[:,i].mean(),sd[i],err[:,i].mean()])
        print(path.stem,key,round(err.mean(),5),round(sd[-1],3))

    for key,counts in [('standard',[512]*6),('adjusted',profile['counts'])]:
        values = [fit(v,counts) for v in volts]
        for f,x in zip(frames,values):
            assert all((v is not None)==a for v,a in zip(f[key],active))
            np.testing.assert_allclose(x,np.asarray(f[key])[active].astype(float))
        assert study['results'][key]['matchingFrames']==20
        summarize(key,values,study['results'][key])

    for key in ('single','median3','mean5'):
        values = []
        for i in range(4,20):
            w = volts[i-4:i+1]
            assert np.ptp(w,axis=0).max()<=4
            v = {'single':w[-1],'median3':np.median(w[-3:],axis=0),'mean5':w.mean(axis=0)}[key]
            values.append(fit(v,[512]*6))
        summarize(key,values,study.get('filterStudy',{}).get('summary',{}).get(key))

if '--csv' in sys.argv:
    with (HERE/'results.csv').open('w',newline='',encoding='utf8') as out:
        writer=csv.writer(out)
        writer.writerow(['study','method','samples','pair','nominal_kohm','mean_kohm','sample_sd_ohm','mean_absolute_deviation_pct'])
        writer.writerows(rows)
print('PASS: 80 scans and 64 matched filter windows')
