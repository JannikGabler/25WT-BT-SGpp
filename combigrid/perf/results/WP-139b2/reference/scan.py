"""WP-139b2: detection of modelled errors by candidate sizes (60-digit arithmetic, policy of tolerances.json).
Usage: scan.py. Noise from sum|c| and points is estimated by 4 units of (2^d L^(d-1)); columns: CT error, then verdicts."""
import sys
from multiprocessing import Pool
sys.dont_write_bytecode = True
from ct_oracle import evaluate, mp, piecewise_linear, combine, one_dim, parse, points, shifted_domain, FUNCS, nodes, lagrange
import ct_oracle
from sensitivity import verdict
def constant(xs, at, x):
    return at(xs[0]) if x < xs[0] else at(xs[-1]) if x > xs[-1] else piecewise_linear(xs, at, x)
def extrap(xs, at, x):
    if len(xs) == 1 or xs[0] <= x <= xs[-1]: return piecewise_linear(xs, at, x)
    p, q = (xs[0], xs[1]) if x < xs[0] else (xs[-2], xs[-1])
    return ((q - x) * at(p) + (x - p) * at(q)) / (q - p)
def swapped(xs, at, x):  # weights of the two ends exchanged in the outer cells
    if xs[0] <= x <= xs[-1]: return piecewise_linear(xs, at, x)
    a, b = (mp.mpf(0), xs[0]) if x < xs[0] else (xs[-1], mp.mpf(1))
    return ((b - x) * at(b) + (x - a) * at(a)) / (b - a)
def cheb(case, wrong):
    """cheb1 interpolation with wrong barycentric weights (-1)^i on the inner-only sets"""
    op,_,fam,b,d,lvl,prob=parse(case); dom=shifted_domain(d); f=FUNCS['cos']; out=[]
    def one(s,k,x):
        n=2**(s+1)-1; bd=s>=b; xs=nodes(fam,n,bd); a,c=map(mp.mpf,dom[k]); t=(mp.mpf(x)-a)/(c-a)
        fs=[f(k,a+(c-a)*u) for u in xs]
        if bd or n==1 or not wrong: return lagrange(xs,fs,t)
        w=[(-1)**i/(t-u) for i,u in enumerate(xs)]
        return mp.fsum(wi*fi for wi,fi in zip(w,fs))/mp.fsum(w)
    return [combine(d,lvl,[[one(s,k,p[k]) for s in range(lvl+1)] for k in range(d)]) for p in points(d)]
V=("-","WARN","FAIL")
def job(c):
    base,ex=evaluate(c); err=max(abs(a-b) for a,b in zip(base,ex)); noise=mp.mpf(4*2.0**-52*40)
    if 'cheb1' in c: v=[("cc-like weights",cheb(c,True))]
    else: v=[(n,evaluate(c,m)[0]) for n,m in (("constant",constant),("extrapolated",extrap),("ends swapped",swapped))]
    return f"{c:42} CT error {float(err):.1e}  "+"  ".join(f"{n}: {V[verdict(x,base,ex,noise)]}" for n,x in v)
cases=[f"interplin/sg/{f}/{b}/d{d}/L{L}/cos-shifted" for f in("equi","cc") for b in("b2","b3") for d,L in((1,2),(2,3),(2,4),(3,3),(3,4),(3,5))]
cases+=[f"interp/sg/cheb1/{b}/d{d}/L{L}/cos-shifted" for b in("b1","b2","b3","bnone") for d,L in((2,3),(2,4),(3,3),(3,4))]
if __name__=="__main__":
    with Pool(12) as p:
        for l in p.imap(job,cases): print(l)
