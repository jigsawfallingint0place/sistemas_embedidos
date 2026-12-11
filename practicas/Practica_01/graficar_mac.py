import csv, pathlib
import matplotlib.pyplot as plt
p=pathlib.Path(__file__).parent
with (p/'datos/mac.csv').open() as f: rows=list(csv.DictReader(f))
for tipo in ['float32','int8']:
    pts=sorted((int(r['MHz']),float(r['ns_MAC'])) for r in rows if r['N']=='1024' and r['formato']==tipo and r['ns_MAC'].strip())
    if len(pts)!=3: raise SystemExit('Completa las tres mediciones para '+tipo)
    plt.plot(*zip(*pts),marker='o',label=tipo)
plt.xlabel('Frecuencia CPU (MHz)');plt.ylabel('ns/MAC');plt.legend();plt.grid(alpha=.3);plt.tight_layout();plt.savefig(p/'datos/mac.png',dpi=160)
