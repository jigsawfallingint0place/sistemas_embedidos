import argparse, platform, time, statistics
import numpy as np

def main():
    p=argparse.ArgumentParser(); p.add_argument('--n',type=int,default=1024); p.add_argument('--reps',type=int,default=1000); args=p.parse_args()
    n,reps=args.n,args.reps
    if n<1 or reps<1: p.error('n y reps deben ser positivos')
    a=[float(i%17-8) for i in range(n)]; b=[float(i%13-6) for i in range(n)]
    x=np.array(a,dtype=np.float32); y=np.array(b,dtype=np.float32)
    def puro():
        s=0.0
        for u,v in zip(a,b): s+=u*v
        return s
    def vector(): return float(np.dot(x,y))
    xi=np.array(a,dtype=np.int8); yi=np.array(b,dtype=np.int8)
    def entero(): return int(np.dot(xi.astype(np.int32),yi.astype(np.int32)))
    assert np.isclose(puro(),vector()) and puro()==entero()
    print('Equipo de ejecución:',platform.platform(),platform.machine())
    for name,fn in [('Python puro',puro),('NumPy float32',vector),('NumPy int8 a int32',entero)]:
        tiempos=[]
        for _ in range(5):
            t=time.perf_counter_ns()
            for _ in range(reps): fn()
            tiempos.append((time.perf_counter_ns()-t)/(n*reps))
        print(f'{name}: {statistics.median(tiempos):.3f} ns/MAC; N={n}; rep={reps}; resultado={fn()}')
if __name__=='__main__': main()
