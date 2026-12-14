import argparse,asyncio,json,time,getpass,threading
import paho.mqtt.client as mqtt
from bleak import BleakClient,BleakScanner
p=argparse.ArgumentParser();p.add_argument('--host',default='localhost');p.add_argument('--user',default='eq7');p.add_argument('--segundos',type=int,default=120);a=p.parse_args()
c=mqtt.Client(mqtt.CallbackAPIVersion.VERSION2,client_id='gw-ble-eq7');c.username_pw_set(a.user,getpass.getpass('Contraseña MQTT: '));ready=threading.Event()
def conn(c,u,f,rc,props):
 if not rc.is_failure:ready.set()
c.on_connect=conn;c.connect(a.host,1883);c.loop_start();counts=[0,0]
async def main():
 d=await BleakScanner.find_device_by_name('7BM1-EQ7',timeout=15)
 if not d:raise RuntimeError('Nodo BLE no encontrado. Desconecta nRF Connect.')
 def notify(ch,b):
  try:seq,luz=map(int,b.decode().split(','))
  except ValueError:return
  counts[0]+=1;info=c.publish('7bm1/eq7/nodo1-ble/telemetria',json.dumps(dict(seq=seq,luz_mV=luz,t_gw=round(time.time(),3))),qos=0)
  if info.rc==mqtt.MQTT_ERR_SUCCESS:counts[1]+=1
 async with BleakClient(d) as ble:
  await ble.start_notify('08fd94b1-a013-5bfc-9a60-df87e3d7a364',notify);await asyncio.sleep(a.segundos);await ble.stop_notify('08fd94b1-a013-5bfc-9a60-df87e3d7a364')
try:
 if not ready.wait(10):raise RuntimeError('Sin CONNACK satisfactorio')
 asyncio.run(main())
finally:c.disconnect();c.loop_stop();print('Notificaciones / publicaciones aceptadas localmente:',counts)
