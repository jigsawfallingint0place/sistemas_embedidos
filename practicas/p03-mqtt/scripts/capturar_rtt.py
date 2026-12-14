import argparse,csv,time,serial
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('puerto');p.add_argument('salida');a=p.parse_args();Path(a.salida).parent.mkdir(parents=True,exist_ok=True)
with serial.Serial(a.puerto,115200,timeout=1) as s,open(a.salida,'w',newline='') as f:
 w=csv.writer(f);w.writerow(['i','rtt_us']);active=False;deadline=time.monotonic()+300
 print('Envia comando cmd/rtt con valor 100 desde otra terminal.')
 while time.monotonic()<deadline:
  line=s.readline().decode(errors='replace').strip()
  if line=='i,rtt_us':active=True;continue
  if active and line.startswith('# perdidos:'):print(line);break
  if active:
   parts=line.split(',')
   if len(parts)==2 and parts[0].isdigit() and (not parts[1] or parts[1].isdigit()):w.writerow(parts);f.flush()
