"""Modelo ilustrativo de red. No usa Wi-Fi, BLE ni broker real."""
from pathlib import Path
import csv,json,numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
P=Path(__file__).resolve().parents[1];D=P/'datos';F=P/'figuras';rng=np.random.default_rng(703)
def save(name,head,rows):
 with (D/name).open('w',newline='') as f:w=csv.writer(f);w.writerow(head);w.writerows(rows)
configs=[('local_sleep',4,100,0),('local_sin_sleep',4,0,0),('publico_sin_sleep',48,0,2),('publico_sleep',48,100,3)]
stats=[];series=[]
for name,base,sleep,lost in configs:
 rtt=base+rng.gamma(2,1.2 if base==4 else 8,100)+rng.uniform(0,sleep,100);mask=np.ones(100,dtype=bool);mask[rng.choice(100,lost,replace=False)]=False;v=rtt[mask];save('rtt_'+name+'_modelo.csv',['i','rtt_us'],[(i,round(x*1000) if ok else '') for i,(x,ok) in enumerate(zip(rtt,mask))]);stats.append([name,*np.round([v.mean(),np.median(v),np.percentile(v,95),v.max()],3).tolist(),lost]);series.append(v)
# Simulación de fase de keepalive: tiempo desde corte = 1.5K - edad del último paquete
lwt=[[k,*np.round(1.5*k-rng.uniform(0,k,3),2).tolist()] for k in [15,5]]
tele=[];ema=1050
for i in range(300):
 luz=int(1050+180*np.sin(i/15)+rng.normal(0,15));ema+=.2*(luz-ema);d={'seq':i,'t':i*1000,'luz_mV':luz,'ema_mV':round(ema,1),'modo':'AUTO','lampara':int(ema<1050),'rssi':-55,'heap':100000};payload=json.dumps(d,separators=(',',':'));tele.append([i,payload,len(payload.encode())])
save('telemetria_modelo.csv',['seq','json','bytes'],tele);save('ble_modelo.csv',['seq','luz_mV','reenviado'],[(i,int(1000+100*np.sin(i/8)),1) for i in range(120)])
qos=[[False,5,0,5,5],[True,5,0,5,0]];save('qos_modelo.csv',['clean_session','qos0_pub','qos0_rx','qos1_pub','qos1_rx'],qos);save('lwt_modelo.csv',['keepalive_s','intento1','intento2','intento3'],lwt)
fig,ax=plt.subplots(figsize=(8,4));ax.boxplot(series,tick_labels=['Local / ahorro','Local / sin ahorro','Internet / sin ahorro','Internet / ahorro']);ax.set_ylabel('RTT modelado (ms)');ax.set_title('Distribución de RTT — datos sintéticos');ax.tick_params(axis='x',rotation=13);fig.tight_layout();fig.savefig(F/'rtt_modelo.png',dpi=170);plt.close(fig)
(D/'resumen_modelo.json').write_text(json.dumps({'rtt':stats,'lwt':lwt,'bytes_mean':float(np.mean([r[2] for r in tele])),'bytes_example':tele[0][2],'payload_example':tele[0][1]},indent=2))
