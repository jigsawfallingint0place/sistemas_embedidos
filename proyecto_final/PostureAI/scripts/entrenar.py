"""Entrena un clasificador lineal de tres posturas y exporta pesos INT8. Datos sintéticos por defecto."""
from pathlib import Path
import argparse,csv,json,time
import numpy as np
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import confusion_matrix,classification_report,accuracy_score
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
R=Path(__file__).resolve().parents[1]
LABELS=['vertical','frontal','lateral']

def synthetic():
    rng=np.random.default_rng(271); rows=[]
    for session in range(20):
        split='train' if session<12 else 'val' if session<16 else 'test'
        offset=rng.normal(0,3,2)
        for label in range(3):
            for window in range(50):
                p,r=rng.normal(0,7,2)
                if label==1:p=rng.choice([-1,1])*rng.uniform(18,48)
                if label==2:r=rng.choice([-1,1])*rng.uniform(18,48)
                p,r=np.deg2rad(np.array([p,r])+offset)
                xyz=np.array([np.sin(r)*np.cos(p),np.cos(p)*np.cos(r),np.sin(p)])
                # Ventanas de 25 lecturas a 50 Hz, ruido y sesgo de montaje sintéticos.
                raw=xyz+rng.normal(0,0.035,(25,3))+rng.normal(0,0.012,3)
                x=np.mean(raw,axis=0); rows.append([f'S{session:02}',split,window,LABELS[label],abs(x[0]),x[1],abs(x[2])])
    return rows

def load(path):
    with open(path,newline='') as f:
        return [[d['sesion'],d['split'],d['ventana'],d['clase'],float(d['abs_x']),float(d['y']),float(d['abs_z'])] for d in csv.DictReader(f)]

def roundaway(x):return np.sign(x)*np.floor(np.abs(x)+.5)

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--csv',type=Path); args=ap.parse_args()
    rows=load(args.csv) if args.csv else synthetic()
    if args.csv is None:
        with open(R/'datos/dataset_sintetico.csv','w',newline='') as f:
            w=csv.writer(f);w.writerow(['sesion','split','ventana','clase','abs_x','y','abs_z']);w.writerows(rows)
    # Impide fuga de sesiones y clases ausentes en cada partición.
    seen={}
    for s,sp,*_ in rows:
        if sp not in ('train','val','test') or (s in seen and seen[s]!=sp):raise ValueError('Partición inválida o fuga de sesiones')
        seen[s]=sp
    X=np.array([r[4:] for r in rows],dtype=np.float64); y=np.array([LABELS.index(r[3]) for r in rows]); split=np.array([r[1] for r in rows]);
    tr=split=='train';va=split=='val';te=split=='test'
    for mask in [tr,va,te]:
        if set(y[mask])!={0,1,2}:raise ValueError('Cada partición requiere las tres clases')
    candidates=[]
    for C in [.1,1,10,100]:
        m=LogisticRegression(C=C,max_iter=2000).fit(X[tr],y[tr]); candidates.append((m.score(X[va],y[va]),C,m))
    _,C,m=max(candidates,key=lambda a:(a[0],-a[1])); W=m.coef_; b=m.intercept_; ws=float(np.max(np.abs(W))/127); xs=1/64
    qw=roundaway(W/ws).astype(np.int8); qb=roundaway(b/(ws*xs)).astype(np.int32)
    qx=np.clip(roundaway(X/xs),-128,127).astype(np.int32)
    scores=qx@qw.astype(np.int32).T+qb; pred=scores.argmax(1); pf=m.predict(X)
    cm=confusion_matrix(y[te],pred[te],labels=[0,1,2]);
    model={'clases':LABELS,'features':['abs_x','y','abs_z'],'W':W.tolist(),'b':b.tolist(),'input_scale':xs,'weight_scale':ws,'W_int8':qw.tolist(),'b_int32':qb.tolist()}
    metrics={'origen':'CSV externo (verificar procedencia)' if args.csv else 'Sintético: no medición física','n':len(rows),'particiones':{s:int((split==s).sum()) for s in ['train','val','test']},'sesiones':{s:len({r[0] for r in rows if r[1]==s}) for s in ['train','val','test']},'C':C,'validacion_float':float(m.score(X[va],y[va])),'exactitud_float':float(accuracy_score(y[te],pf[te])),'exactitud_int8':float(accuracy_score(y[te],pred[te])),'acuerdo_float_int8':float((pf[te]==pred[te]).mean()),'confusion':cm.tolist(),'clasificacion':classification_report(y[te],pred[te],target_names=LABELS,output_dict=True,zero_division=0),'parametros_float_bytes':48,'parametros_int8_bytes':21}
    (R/'modelo/modelo.json').write_text(json.dumps(model,indent=2));(R/'datos/metricas.json').write_text(json.dumps(metrics,indent=2))
    def init(a):return '{'+','.join(init(i) if isinstance(i,list) else str(i) for i in a)+'}'
    header=f'''#pragma once\n#include <stdint.h>\n#include <math.h>\nstatic const int8_t W[3][3]={init(qw.tolist())};\nstatic const int32_t B[3]={init(qb.tolist())};\nstatic inline int8_t quant(float x){{int v=(int)roundf(x*64.0f);return (int8_t)(v<-128?-128:v>127?127:v);}}\nstatic inline int infer(const float f[3]){{int8_t q[3]={{quant(f[0]),quant(f[1]),quant(f[2])}};int best=0;int32_t high=INT32_MIN;for(int c=0;c<3;c++){{int32_t score=B[c];for(int j=0;j<3;j++)score+=(int32_t)W[c][j]*q[j];if(score>high){{high=score;best=c;}}}}return best;}}\n'''
    (R/'firmware/PostureAI/modelo_int8.h').write_text(header)
    with open(R/'datos/test_vectores.csv','w',newline='') as f:
        w=csv.writer(f);w.writerow(['abs_x','y','abs_z','label','pred_int8']);w.writerows([*a,int(b),int(c)] for a,b,c in zip(X[te],y[te],pred[te]))
    plt.rcParams.update({'font.size':10,'axes.spines.top':False,'axes.spines.right':False})
    fig,ax=plt.subplots(figsize=(6,4));im=ax.imshow(cm,cmap='Blues');ax.set_xticks(range(3),LABELS);ax.set_yticks(range(3),LABELS);ax.set_xlabel('Predicción');ax.set_ylabel('Etiqueta sintética');
    for i in range(3):
        for j in range(3):ax.text(j,i,cm[i,j],ha='center',va='center',color='white' if cm[i,j]>cm.max()/2 else '#142e42',fontweight='bold')
    ax.set_title('Matriz de confusión · prueba sintética');fig.tight_layout();fig.savefig(R/'figuras/confusion.png',dpi=160);plt.close(fig)
    fig,ax=plt.subplots(figsize=(6.4,3.6));
    for i,name in enumerate(LABELS):ax.scatter(X[te&(y==i),0],X[te&(y==i),2],s=12,alpha=.6,label=name)
    ax.set(xlabel='|ax| (g)',ylabel='|az| (g)',title='Separación de clases · datos sintéticos');ax.legend();fig.tight_layout();fig.savefig(R/'figuras/clases.png',dpi=160);plt.close(fig)
    print(json.dumps(metrics,indent=2))
if __name__=='__main__':main()
