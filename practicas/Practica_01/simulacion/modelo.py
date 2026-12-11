"""Modelo didáctico determinista, no emulación del ESP32 ni mediciones físicas."""
import csv, pathlib, math
ROOT=pathlib.Path(__file__).resolve().parents[1]
D=ROOT/'simulacion'
# Duraciones hipotéticas de cada vuelta: 8 us, 1008 us y 12 caracteres UART 8N1.
MODES={'Libre':8,'delay(1)':1008,'UART por vuelta':8+math.ceil(12*10*1e6/115200)}
def sim(step, duration=6_000_000):
    t=0; next_led=250000; next_report=1000000; state=False; rising=[]; reports=[]; count=0; edges=[]
    while t<=duration+step:
        count+=1
        if t>=next_led:
            state=not state; edges.append((t,int(state))); next_led+=250000
            if state:rising.append(t)
        if t>=next_report:
            reports.append((t,count)); count=0; next_report+=1000000
        if len(reports)>=6:break
        t+=step
    periods=[(b-a)/1000 for a,b in zip(rising,rising[1:])]
    return edges,reports,periods
with (D/'superlazo_modelo.csv').open('w') as f:
    w=csv.writer(f);w.writerow(['modo','paso_us','iteraciones_s_media','periodo_ms_medio','error_max_ms']);
    for name,step in MODES.items():
        e,r,p=sim(step); w.writerow([name,step,round(sum(n for t,n in r)/6,2),round(sum(p)/len(p),5),round(max(abs(x-500) for x in p),5)])
with (D/'mac_modelo.csv').open('w') as f:
    w=csv.writer(f);w.writerow(['MHz','N','formato','ciclos_MAC_supuesto','ns_MAC_modelado']);
    for mhz,n in [(240,1024),(160,1024),(80,1024),(240,256),(240,4096),(240,512)]:
        for typ,c in [('float32',6),('int8',4)]:
            cycles=c+128/n;w.writerow([mhz,n,typ,cycles,1000*cycles/mhz])
