import argparse, csv, time
import serial
p=argparse.ArgumentParser();p.add_argument('puerto');p.add_argument('salida');p.add_argument('--segundos',type=float,default=60);a=p.parse_args()
with serial.Serial(a.puerto,115200,timeout=.2) as s, open(a.salida,'w',newline='') as f:
    end=time.monotonic()+a.segundos; writer=csv.writer(f); width=None
    while time.monotonic()<end:
        line=s.readline().decode('utf-8',errors='replace').strip()
        fields=line.split(',')
        if fields[0] in ('t_us','t_ms'):
            if width is None: width=len(fields);writer.writerow(fields)
        elif width and len(fields)==width:
            try: [float(x) for x in fields]
            except ValueError: continue
            writer.writerow(fields)
