"""Modelo de cola determinista y análisis de CSV de periodos reales.
Uso: python scripts/analisis.py [ruta_a_csv ...] desde s20.
"""
import csv, sys, statistics as st
from pathlib import Path
from collections import deque
ROOT=Path(__file__).resolve().parents[1]
def modelo(cap=1, servicio=25, duracion=1000):
    cola=deque(); fin=None; p=d=c=0; filas=[]
    for t in range(duracion+1):
        if fin==t: c+=1; fin=None
        if fin is None and cola: cola.popleft(); fin=t+servicio
        if t<duracion and t%10==0:
            p+=1
            if fin is None: fin=t+servicio
            elif len(cola)<cap: cola.append(t)
            else: d+=1
        filas.append((t,p,d,c,len(cola),int(fin is not None)))
    return filas
if __name__=='__main__':
    filas=modelo()
    with (ROOT/'datos/cola_modelo.csv').open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['t_ms','producidas','descartadas','completadas','en_cola','en_servicio']);w.writerows(filas)
    print('Modelo de cola:',filas[-1])
    for ruta in sys.argv[1:]:
        with open(ruta,newline='') as f: x=[float(r['periodo_us']) for r in csv.DictReader(f)]
        if len(x)!=100: raise ValueError('Se requieren 100 intervalos')
        print(ruta, 'media',st.mean(x),'desv. poblacional',st.pstdev(x),'máximo',max(x),'error absoluto máximo',max(abs(t-10000) for t in x))
