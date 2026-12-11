"""Captura ventanas de 0.5 s con etiqueta manual. Cambiar sesión entre tomas independientes."""
import argparse,csv,time
from pathlib import Path
import serial
p=argparse.ArgumentParser();p.add_argument('puerto');p.add_argument('sesion');p.add_argument('split',choices=['train','val','test']);p.add_argument('clase',choices=['vertical','frontal','lateral']);p.add_argument('--n',type=int,default=30);p.add_argument('--salida',type=Path,default=Path(__file__).resolve().parents[1]/'datos/dataset_real.csv');a=p.parse_args()
exists=a.salida.exists() and a.salida.stat().st_size>0
with serial.Serial(a.puerto,115200,timeout=2) as s,open(a.salida,'a',newline='') as f:
    time.sleep(3);s.reset_input_buffer();w=csv.writer(f)
    if not exists:w.writerow(['sesion','split','ventana','clase','abs_x','y','abs_z'])
    count=0;deadline=time.monotonic()+a.n*2+15
    while count<a.n and time.monotonic()<deadline:
        parts=s.readline().decode(errors='replace').strip().split(',')
        if len(parts)!=4:continue
        try:ms,x,y,z=map(float,parts)
        except ValueError:continue
        w.writerow([a.sesion,a.split,count,a.clase,x,y,z]);f.flush();count+=1
    print(f'{count} ventanas guardadas en {a.salida}')
    if count<a.n:raise SystemExit('Captura incompleta: revisar conexión')
