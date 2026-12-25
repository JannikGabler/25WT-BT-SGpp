import io, contextlib, sys, collections
def load(o,n):
    g={}; sys.argv=['x',o,n]
    with contextlib.redirect_stdout(io.StringIO()): exec(open('combigrid/perf/results/WP-144/user-inputs/compare.py').read(), g)
    return g
W='combigrid/perf/.work/wp144/ui/'
A=load(W+'old.txt',W+'new.txt'); S=load(W+'old-shift.txt',W+'new-shift.txt'); T=load(W+'old-theta.txt',W+'new-theta.txt')
silent=A['silent']
sel=lambda r: r['criteria'] in ('rel 1e-2','rel 1e-4','rel 1e-8')
def bad(runs,f,gain):
    v=[r for r in runs.values() if sel(r) and r['f']==f and (r['gain']=='interp')==(gain=='interp')]
    v=[r for r in v if r['error']==r['error']]
    big=lambda r: r['error']>0.01*r['scale']
    return f"{sum(map(silent,v)):4d}/{sum(big(r) and r['stop']=='E' for r in v):4d}/{len(v):4d}"
print('relative tolerance only: silent / budget used up with error > 1 % / calls')
print(f"{'function':28s}{'gain':8s}{'old':>16s}{'new':>16s}{'old, f+1':>16s}{'new, f+1':>16s}{'new, theta=0':>16s}")
for f in sorted({r['f'] for r in A['new'].values()}):
    for g in ('quad','interp'):
        c=[bad(x,f,g) for x in (A['old'],A['new'],S['old'],S['new'],T['new'])]
        if any(not e.startswith('   0/   0') for e in c): print(f"{f:28s}{g:8s}"+''.join(f"{e:>16s}" for e in c))
print()
import statistics
normal=('genz gauss','genz osc','genz cont','genz product peak','rosenbrock','sphere','deviation f-f(center)','griewank')
for d in (1,2,5,10,30):
    q=[]; e=[]
    for k,n in A['new'].items():
        t=T['new'][k]
        if n['f'] in normal and n['d']==d and sel(n) and n['stop']=='T' and n['usage']=='root':
            q.append(t['evals']/n['evals']); e.append(t['stop']!='T')
    if q: print(f"theta=0 vs 0.5, functions without this problem, d={d}: evaluations median {statistics.median(q):.2f}x, 90 % quantile {sorted(q)[int(.9*len(q))]:.2f}x, tolerance no longer met within the budget {sum(e)}/{len(e)}")
print('\nabs + rel, start root, functions 0 at the root (error > 1 % reported as tolerance / calls)')
for c in ('rel 1e-4','rel 1e-4 abs 1e-10','rel 1e-4 abs 1e-10 min 1'):
    for name,X in (('old',A['old']),('new',A['new']),('new theta=0',T['new'])):
        v=[r for r in X.values() if r['criteria']==c and r['usage']!='level 2' and r['root']<=1e-14*r['scale'] and r['scale']>0 and r['error']==r['error']]
        nd=[r for r in v if r['f'] in ('linear','sum sin(2 pi x)','prod sin(2 pi x)') and r['gain']!='interp']
        print(f"{c:26s} {name:12s} silent {sum(map(silent,v)):5d}/{len(v)}   integral 0: budget used up {sum(r['stop']=='E' for r in nd):4d}/{len(nd)}")
