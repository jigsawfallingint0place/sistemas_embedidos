"""Resumen de registros físicos: etiqueta real por toma y métricas observadas. CSV: real,predicha,latencia_us,heap_libre."""
import argparse,csv,statistics,json
p=argparse.ArgumentParser();p.add_argument('csv');a=p.parse_args()
with open(a.csv) as f:r=list(csv.DictReader(f))
if not r:raise SystemExit('Sin mediciones')
lat=sorted(float(x['latencia_us']) for x in r);heap=[int(x['heap_libre']) for x in r];print(json.dumps({'n':len(r),'exactitud':sum(x['real']==x['predicha'] for x in r)/len(r),'latencia_media_us':statistics.mean(lat),'latencia_p95_us':lat[max(0,__import__('math').ceil(.95*len(lat))-1)],'latencia_max_us':max(lat),'heap_libre_min_bytes':min(heap)},indent=2))
