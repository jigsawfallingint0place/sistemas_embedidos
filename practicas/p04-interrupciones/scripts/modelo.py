from pathlib import Path
import csv,json
import numpy as np
import matplotlib.pyplot as plt
root=Path(__file__).resolve().parents[1]; d=root/'datos'; figs=root/'figuras'; rng=np.random.default_rng(704)
def save(name,header,rows):
 with (d/(name+'_modelo.csv')).open('w',newline='') as f:
  w=csv.writer(f);w.writerow(header);w.writerows(rows)
def stats(x):return [float(np.min(x)),float(np.mean(x)),float(np.percentile(x,99)),float(np.max(x))]
# Explicit hypothetical event model: baseline loop 4 us, ISR cost 2 us, perfect generator.
pulses=[]
for carga in [0,2000]:
 for f in [100,1000,10000,50000]:
  step=(4+carga)/(1-f*2e-6); t=np.arange(0,5e6,step); level=(t*f/1e6)%1<.5
  n=int(np.sum(~level[:-1]&level[1:])); pulses.append([f,carga,5*f,n,5*f,round(len(t)/5)])
save('pulsos',['f_Hz','carga_us','esperados','sondeo','interrupcion_ideal','iter_por_s'],pulses)
lat={0:np.round(2+rng.exponential(.8,500),1),100:np.round(102+rng.exponential(.8,500),1)}
save('latencia',['seccion_us','latencia_us'],[(k,v) for k,x in lat.items() for v in x]);
fig,axs=plt.subplots(1,2,figsize=(9,3.2));
for ax,(k,x) in zip(axs,lat.items()):ax.hist(x,bins=20,color='#247c87');ax.set(title=f'Sección de {k} µs',xlabel='Latencia (µs)',ylabel='Muestras');ax.grid(alpha=.2)
fig.suptitle('Modelo sintético de latencia (500 eventos por grupo)');fig.tight_layout();fig.savefig(figs/'latencia.png',dpi=150);plt.close(fig)
periods=[]; summaries=[]; fig,axs=plt.subplots(2,2,figsize=(9,6))
for mode,f in [('millis',100),('timer',100),('timer',1000)]:
 for load in [0,3000]:
  n=f*10; T=1e6/f; t=np.arange(n+1)*T; phase=t%47000; delay=np.where((phase<load)&(t>0),load-phase,0); noise=rng.integers(0,4,n+1)
  tick=t+noise if mode=='timer' else t+delay+noise; attention=np.maximum(tick,t+delay)+20 if mode=='timer' else tick
  per=np.diff(tick); wait=attention[1:]-tick[1:]; overflow=0 if mode=='timer' else None
  summaries.append([mode,f,load,float(per.mean()),float(per.std()),float(per.min()),float(per.max()),float(wait.max()) if mode=='timer' else None,overflow]);periods.extend((mode,f,load,i+1,a,b) for i,(a,b) in enumerate(zip(per,wait)))
  if f==100:
   ax=axs[0 if mode=='millis' else 1,0 if not load else 1];ax.hist(per,bins=35,color='#247c87');ax.set(title=f'{mode} / carga {load} µs',xlabel='Periodo (µs)',ylabel='Muestras');ax.grid(alpha=.2)
fig.suptitle('Periodos simulados a 100 Hz');fig.tight_layout();fig.savefig(figs/'periodos.png',dpi=150);plt.close(fig)
save('periodos',['metodo','f_Hz','carga_us','i','periodo_us','retraso_us'],periods);save('resumen_periodos',['metodo','f_Hz','carga_us','media_us','sigma_us','min_us','max_us','retraso_max_us','desbordes'],summaries)
# Illustrative race interleavings: read e, update both, read s; or atomic pair.
race=[]
for protect in [0,1]:
 rate=800000 if not protect else 600000
 for i in range(3):
  # 10,000 interrupts/s, 5 seconds; assumed vulnerable interval 0.25 us at 800k reads/s
  bad=int(rng.binomial(50000,.2)) if not protect else 0;race.append([protect,10000,rate,bad])
save('carrera',['protegido','eventos_por_s','lecturas_por_s','inconsistentes'],race)
# Model button sequence: 10 short presses, alternating offset from each 1 s block.
press=np.array([2000*i+(100 if i%2 else 700) for i in range(1,11)]); base=int(np.sum(press%1000>=500)); flancos=10*6
node=[[base,None,None,None],[10,10,flancos,0],[10,10,flancos,60*49]]
save('nodo',['cambios','aceptadas','flancos','perdidos_60s'],node)
# Wiring diagram is conceptual, not a photo.
fig,ax=plt.subplots(figsize=(9,3));ax.axis('off');ax.set(xlim=(0,10),ylim=(0,4))
for x,y,w,h,t in [(0.3,1,2.5,2,'ESP32\nGPIO25 salida'),(7.2,1,2.5,2,'ESP32\nGPIO26 entrada')]:ax.add_patch(plt.Rectangle((x,y),w,h,fc='#e7f2f4',ec='#185e68',lw=2));ax.text(x+w/2,y+h/2,t,ha='center',va='center',fontsize=12)
ax.plot([2.8,4.1],[2,2],color='#185e68',lw=2);ax.add_patch(plt.Rectangle((4.1,1.8),1.8,.4,fc='#f2c98d',ec='#805d28'));ax.plot([5.9,7.2],[2,2],color='#185e68',lw=2);ax.text(5,2.45,'330 Ω',ha='center',fontsize=12);ax.text(5,.35,'Puente de prueba sobre la misma placa · lógica 3.3 V',ha='center');fig.tight_layout();fig.savefig(figs/'puente.png',dpi=150);plt.close(fig)
summary={'pulsos':pulses,'latencia':{str(k):stats(x) for k,x in lat.items()},'periodos':summaries,'carrera':race,'nodo':node};(d/'resumen_modelo.json').write_text(json.dumps(summary,indent=2));print(json.dumps(summary,indent=2))
