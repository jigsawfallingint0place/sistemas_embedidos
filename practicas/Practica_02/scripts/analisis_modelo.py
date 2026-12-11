"""Ensayos sintéticos reproducibles; no son mediciones de ESP32."""
from pathlib import Path
import csv, json, numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
P=Path(__file__).resolve().parents[1]; D=P/'datos'; F=P/'figuras';D.mkdir(exist_ok=True);F.mkdir(exist_ok=True)
rng=np.random.default_rng(702)
def write(name,header,rows):
    with (D/name).open('w',newline='') as f:
        w=csv.writer(f);w.writerow(header);w.writerows(rows)
def filt(x):
    ma=lambda n: np.convolve(np.pad(x,(n-1,0),constant_values=x[0]),np.ones(n)/n,'valid')
    def ema(a):
        y=np.empty(len(x));y[0]=x[0]
        for i in range(1,len(x)):y[i]=y[i-1]+a*(x[i]-y[i-1])
        return y
    return np.array([x,ma(8),ma(16),ema(.2),ema(.05)])
def save(name):
    plt.tight_layout();plt.savefig(F/name,dpi=160);plt.close()
# Modelo ADC: zona muerta, ganancia/offset y ruido; ajuste sólo zona intermedia.
v=np.array([50,300,800,1400,2000,2600,3200]);counts=np.clip(np.rint((v[:,None]-85)/.752+rng.normal(0,4,(7,64))),0,4095);m=counts.mean(1);ideal=m*3300/4095;api=np.clip(m*.76+78,0,3300);slope,offset=np.polyfit(m[1:-1],v[1:-1],1);fit=m*slope+offset
adc=np.column_stack((v,m,ideal,api,fit,abs(v-ideal),abs(v-api),abs(v-fit)));write('adc_modelo.csv',['referencia_mV','cuenta_media','ideal_mV','api_modelada_mV','ajuste_mV','error_ideal','error_api_modelada','error_ajuste'],adc.round(3))
plt.figure(figsize=(7.2,3.4));plt.plot(v,v,'--',label='Referencia ideal');plt.plot(v,ideal,'o-',label='Conversión nominal');plt.plot(v,fit,'s-',label='Recta ajustada');plt.xlabel('Entrada del modelo (mV)');plt.ylabel('Salida estimada (mV)');plt.legend();plt.grid(alpha=.2);save('adc.png')
# Ruido: traza estacionaria y escalón independiente sin ruido.
x=1400+rng.normal(0,32,2000);pot=1500+rng.normal(0,4,2000);ys=filt(x);step=np.r_[np.full(50,800.),np.full(200,1600.)];st=filt(step);sig=ys[:,200:].std(axis=1,ddof=1);t90=[int(np.argmax(y[50:]>=1520))*10 for y in st];names=['Crudo','MA8','MA16','EMA 0.2','EMA 0.05'];filterrows=[[n,round(float(s),3),round(float((1-s/sig[0])*100),2),t] for n,s,t in zip(names,sig,t90)];write('filtros_modelo.csv',['filtro','sigma_mV','reduccion_pct','t90_ms_desde_primera_muestra'],filterrows);write('traza_filtros.csv',['t_ms','crudo','ma8','ma16','ema20','ema05'],np.column_stack((np.arange(len(x))*10,ys.T)).round(3))
plt.figure(figsize=(7.2,3.4));
for n,y in zip(names,ys):plt.plot(np.arange(200)*10,y[:200],label=n,alpha=.85,linewidth=1)
plt.xlabel('Tiempo (ms)');plt.ylabel('Tensión (mV)');plt.legend(ncol=3,fontsize=8);plt.grid(alpha=.2);save('ruido.png')
plt.figure(figsize=(7.2,3.4));
for n,y in zip(names,st):plt.plot((np.arange(len(y))-50)*10,y,label=n)
plt.axhline(1520,ls=':',color='gray');plt.xlim(-60,800);plt.xlabel('Tiempo desde escalón (ms)');plt.ylabel('Tensión (mV)');plt.legend(ncol=3,fontsize=8);plt.grid(alpha=.2);save('escalon.png')
# Rebote: diez pulsaciones espaciadas y tres rápidas (45 ms de pulsación).
def bounce(starts,width):
    z=np.ones(max(starts)+width+200,dtype=int)
    for t in starts:
        z[t:t+width]=0
        for off in [2,4,9,11]:z[t+off:t+off+1]=1
        for off in [2,6]:z[t+width+off:t+width+off+1]=0
    return z
def count(z,window):
    stable=last=1;changed=0;events=[]
    for t,x in enumerate(z):
        if x!=last:last=x;changed=t
        if x!=stable and t-changed>=window:
            stable=x
            if x==0:events.append(t)
    return events
z=bounce([100+i*400 for i in range(10)],180);fast=bounce([100,260,420],45);deb=[[w,10,len(count(z,w)),3,len(count(fast,w))] for w in [0,5,30,100]];write('rebote_modelo.csv',['ventana_ms','pulsaciones_lentas','registradas_lentas','pulsaciones_rapidas','registradas_rapidas'],deb)
plt.figure(figsize=(7.2,2.7));plt.step(np.arange(220),z[80:300],where='post',label='Entrada cruda');plt.scatter([t-80 for t in count(z,30) if 80<=t<300],[0]*len([t for t in count(z,30) if 80<=t<300]),marker='o',label='Evento aceptado (30 ms)');plt.xlabel('Tiempo (ms)');plt.yticks([0,1],['LOW','HIGH']);plt.legend();plt.grid(alpha=.2);save('rebote.png')
# Histéresis: penumbra más dos excursiones reales del modelo.
t=np.arange(6000)*.01; light=1050+65*np.sin(2*np.pi*.8*t)+rng.normal(0,28,len(t));light[(t>=20)&(t<25)]=760+rng.normal(0,15,sum((t>=20)&(t<25)));light[(t>=40)&(t<45)]=1320+rng.normal(0,15,sum((t>=40)&(t<45)));ema=filt(light)[3];simple=ema<1050;h=[];state=False
for e in ema:
    if e<900:state=True
    elif e>1200:state=False
    h.append(state)
h=np.array(h);trans=lambda a:int(np.count_nonzero(np.diff(np.r_[False,a])))
write('histeresis_modelo.csv',['t_s','crudo_mV','ema_mV','umbral_simple','histeresis'],np.column_stack((t,light,ema,simple.astype(int),h.astype(int))).round(3));plt.figure(figsize=(7.2,3.4));plt.plot(t,ema,label='EMA');plt.axhline(900,ls='--',label='Encendido');plt.axhline(1200,ls='--',label='Apagado');plt.plot(t,800+100*h,label='Estado histéresis');plt.xlabel('Tiempo (s)');plt.ylabel('mV / estado escalado');plt.legend(ncol=2,fontsize=8);plt.grid(alpha=.2);save('histeresis.png')
summary={'adc':adc.round(2).tolist(),'slope':float(slope),'offset':float(offset),'filtros':filterrows,'pot_sigma':float(pot.std(ddof=1)),'rebote':deb,'simple':trans(simple),'histeresis':trans(h)};(D/'resumen_modelo.json').write_text(json.dumps(summary,indent=2));print(json.dumps(summary,indent=2))
