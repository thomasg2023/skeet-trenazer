# SAM (8bit „C64“ hlas) → 8 kHz / 8 bit pro piezo PT-2040PQ
import numpy as np, scipy.signal as sg, scipy.io.wavfile as wf, wave
H=[('home','HOME'),('shooting','SHOOTING'),('loading','LOADING'),('endload','END LOAD'),('connect','CONNECT'),('disconnect','DISCONNECT'),
   ('fullbat','FULL BATTERY'),('halfbat','HALF BATTERY'),('shutdown','SHUT DOWN'),('charging','CHARGING'),('fullmem','FULL MEMORY'),('error','ERROR')]
SR=8000; out=[]
for k,t in H:
    r,x=wf.read(f'sam_{k}.wav'); x=(x.astype(np.float32)-128)/128
    e=np.abs(x)>0.05*np.abs(x).max(); x=x[max(0,np.argmax(e)-200):len(x)-np.argmax(e[::-1])+400]
    y=sg.resample_poly(x,SR,r)
    b,a=sg.butter(2,300/(SR/2),'high'); y=sg.lfilter(b,a,y)
    b,a=sg.butter(2,[1500/(SR/2),3800/(SR/2)],'band'); y=y+1.0*sg.lfilter(b,a,y)
    y/=np.abs(y).max(); y=np.sign(y)*np.abs(y)**0.5; y=np.clip(y*1.3,-1,1)
    n=int(0.008*SR); w=np.ones(len(y)); w[:n]=np.linspace(0,1,n); w[-n:]=np.linspace(1,0,n); y*=w
    u=np.clip(np.round(128+y*127),0,255).astype(np.uint8); out.append((k,t,u))
with open('hlasky.h','w') as f:
    f.write('// Hlášky pro piezo: 8 kHz, 8 bit (128 = ticho). Hlas SAM (Software Automatic Mouth, 8bit počítače typu C64), anglicky.\n#pragma once\n#include <stdint.h>\n')
    for k,t,u in out: f.write(f'// "{t}"\nconst uint8_t HL_{k}[{len(u)}] = {{'+','.join(map(str,u))+'};\n')
    f.write('struct Hlaska { const char* jm; const uint8_t* d; uint32_t n; };\nconst Hlaska HLASKY[] = {\n'+''.join(f'  {{"{k}", HL_{k}, {len(u)}}},\n' for k,t,u in out)+'};\nconst uint8_t HLASEK = sizeof(HLASKY)/sizeof(HLASKY[0]);\n')
    f.write('enum { '+', '.join(f'H_{k.upper()}' for k,t,u in out)+' };\n')
o=wave.open('ukazka_sam.wav','wb'); o.setnchannels(1); o.setsampwidth(1); o.setframerate(SR)
for k,t,u in out: o.writeframes(u.tobytes()+b'\x80'*int(0.5*SR))
o.close(); print(sum(len(u) for *_,u in out)//1024,'kB')
