import argparse, pathlib, time
import numpy as np
import matplotlib.pyplot as plt
import serial
p=argparse.ArgumentParser();p.add_argument('puerto');p.add_argument('segundos',type=int);p.add_argument('nombre');p.add_argument('columna',type=int,nargs='?',default=1);a=p.parse_args()
root=pathlib.Path(__file__).resolve().parents[1]; grupos={}
with serial.Serial(a.puerto,115200,timeout=.3) as ser, (root/'datos'/f'{a.nombre}_real.csv').open('w') as out, (root/'datos'/'resumenes.txt').open('a') as res:
 fin=time.monotonic()+a.segundos
 while time.monotonic()<fin:
  line=ser.readline().decode(errors='replace').strip()
  if line.startswith('#'): print(line);res.write(line+'\n');continue
  try: v=[float(x) for x in line.split(',')];grupos.setdefault(v[0],[]).append(v[a.columna]);out.write(line+'\n')
  except (ValueError,IndexError): pass
if not grupos: raise SystemExit('Sin datos: comprobar puerto y firmware')
for k,v in sorted(grupos.items()):
 x=np.array(v);print(k,len(x),x.min(),x.mean(),x.std(),np.percentile(x,99),x.max());plt.hist(x,bins=40,alpha=.55,label=str(k))
plt.xlabel('Tiempo (µs)');plt.ylabel('Muestras');plt.legend();plt.tight_layout();plt.savefig(root/'evidencias'/f'{a.nombre}_real.png',dpi=160)
