import argparse,csv,json,time,getpass,os
from pathlib import Path
import paho.mqtt.client as mqtt
p=argparse.ArgumentParser();p.add_argument('host');p.add_argument('--user',default='eq7');p.add_argument('--equipo',default='eq7');p.add_argument('--out',default='datos/telemetria_real.csv');p.add_argument('--segundos',type=int,default=300);a=p.parse_args()
fields=['seq','t','luz_mV','ema_mV','modo','lampara','rssi','heap','t_gw'];last={};loss={};received={};duplicates={};Path(a.out).parent.mkdir(parents=True,exist_ok=True)
with open(a.out,'w',newline='') as f:
 w=csv.writer(f);w.writerow(['t_rx','topico']+fields)
 def conn(c,u,flags,rc,props):
  if not rc.is_failure:c.subscribe(f'7bm1/{a.equipo}/+/telemetria',qos=0)
 def msg(c,u,m):
  try:
   d=json.loads(m.payload);seq=int(d['seq'])
  except (ValueError,KeyError,TypeError):return
  k=m.topic;prev=last.get(k)
  if prev is not None:
   if seq>prev+1:loss[k]=loss.get(k,0)+seq-prev-1
   elif seq==prev:duplicates[k]=duplicates.get(k,0)+1
   elif seq<prev:print('Reinicio o desorden:',k,prev,seq)
  last[k]=seq;received[k]=received.get(k,0)+1;w.writerow([time.time(),k]+[d.get(x,'') for x in fields]);f.flush()
 c=mqtt.Client(mqtt.CallbackAPIVersion.VERSION2,client_id=f'registro-{a.equipo}-{os.getpid()}');c.username_pw_set(a.user,getpass.getpass('Contraseña MQTT: '));c.on_connect=conn;c.on_message=msg;c.connect(a.host,1883,30);c.loop_start()
 try:time.sleep(a.segundos)
 except KeyboardInterrupt:pass
 finally:c.disconnect();c.loop_stop()
print('Recibidos',received,'huecos internos',loss,'duplicados',duplicates)
