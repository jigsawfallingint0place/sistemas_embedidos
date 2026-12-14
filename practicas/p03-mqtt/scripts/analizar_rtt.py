import argparse,csv
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
p=argparse.ArgumentParser();p.add_argument('csv',nargs='+');p.add_argument('--salida',default='figuras/rtt_real.png');a=p.parse_args();series=[];names=[]
for name in a.csv:
 with open(name) as f: rows=list(csv.DictReader(l for l in f if not l.startswith('#')))
 vals=np.array([float(r['rtt_us'])/1000 for r in rows if r['rtt_us'].strip()]);loss=100-len(vals)
 if len(vals)==0:print(name,'sin respuestas');continue
 print(name,'media,p50,p95,max,perdidos',*np.round([vals.mean(),np.percentile(vals,50),np.percentile(vals,95),vals.max()],3),loss)
 series.append(vals);names.append(Path(name).stem)
if series:
 plt.figure(figsize=(8,4));plt.boxplot(series,tick_labels=names);plt.ylabel('RTT (ms)');plt.xticks(rotation=15,ha='right');plt.tight_layout();Path(a.salida).parent.mkdir(exist_ok=True,parents=True);plt.savefig(a.salida,dpi=160)
