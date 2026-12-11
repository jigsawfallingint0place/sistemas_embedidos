"""Conversión a LiteRT INT8 con TensorFlow instalado aparte. No ejecutada en el entorno de entrega."""
from pathlib import Path
import argparse,json,csv
import numpy as np
import tensorflow as tf
R=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser();p.add_argument('--csv',type=Path,default=R/'datos/dataset_sintetico.csv');args=p.parse_args()
m=json.loads((R/'modelo/modelo.json').read_text());
with args.csv.open() as f: rows=list(csv.DictReader(f))
features=lambda rr:np.array([[float(r[k]) for k in m['features']] for r in rr],np.float32)
train=features([r for r in rows if r['split']=='train']);test=[r for r in rows if r['split']=='test'];X=features(test);y=np.array([m['clases'].index(r['clase']) for r in test]);
net=tf.keras.Sequential([tf.keras.Input((3,)),tf.keras.layers.Dense(3)]);net.layers[-1].set_weights([np.array(m['W'],np.float32).T,np.array(m['b'],np.float32)])
conv=tf.lite.TFLiteConverter.from_keras_model(net);conv.optimizations=[tf.lite.Optimize.DEFAULT]
def representative():
    for x in train[::max(1,len(train)//300)]:yield [x.reshape(1,3)]
conv.representative_dataset=representative;conv.target_spec.supported_ops=[tf.lite.OpsSet.TFLITE_BUILTINS_INT8];conv.inference_input_type=tf.int8;conv.inference_output_type=tf.int8
blob=conv.convert();(R/'modelo/posture_int8.tflite').write_bytes(blob)
header='#pragma once\n#include <stdint.h>\nalignas(16) static const unsigned char posture_model[]={'+','.join(map(str,blob))+'};\n'
(R/'firmware/litert/main/modelo_tflite.h').write_text(header)
i=tf.lite.Interpreter(model_content=blob);i.allocate_tensors();a=i.get_input_details()[0];b=i.get_output_details()[0];scale,zp=a['quantization'];pred=[]
for x in X:
    q=np.clip(np.rint(x/scale+zp),-128,127).astype(np.int8).reshape(1,3);i.set_tensor(a['index'],q);i.invoke();pred.append(int(i.get_tensor(b['index']).argmax()))
result={'exactitud_test_litert':float(np.mean(y==pred)),'bytes_tflite':len(blob),'origen':str(args.csv)};(R/'datos/metricas_litert.json').write_text(json.dumps(result,indent=2));print(result)
