# Tomášovy anglické hlášky (Diktafon) → 8 kHz / 8 bit pro piezo PT-2040PQ
import numpy as np, scipy.signal as sg, scipy.io.wavfile as wf, wave
H=[('home','HOME',2.34,2.70),('shooting','SHOOTING',3.22,3.74),('loading','LOADING',4.16,4.64),('endload','END LOAD',4.96,5.72),
   ('connect','CONNECT',6.26,6.78),('disconnect','DISCONNECT',7.10,7.78),('fullbat','FULL BATTERY',8.10,8.86),('halfbat','HALF BATTERY',9.10,9.86),
   ('shutdown','SHUT DOWN',10.16,10.78),('charging','CHARGING',11.42,11.96),('fullmem','FULL MEMORY',12.38,13.04),('error','ERROR',13.50,13.82)]
r,x=wf.read('rec.wav'); x=x.astype(np.float32)/32768
SR=8000; out=[]
for k,t,a,b in H:
    y=x[int((a-0.06)*r):int((b+0.10)*r)]
    y=sg.resample_poly(y,SR,r)
    b1,a1=sg.butter(2,350/(SR/2),'high'); y=sg.lfilter(b1,a1,y)
    b1,a1=sg.butter(2,[1500/(SR/2),3600/(SR/2)],'band'); y=y+1.2*sg.lfilter(b1,a1,y)
    y/=np.abs(y).max()
    env=np.convolve(np.abs(y),np.ones(80)/80,'same'); y=y*np.clip((env-0.02)/0.04,0,1)
    y=np.sign(y)*np.abs(y)**0.35; y=np.clip(y*1.5,-1,1)
    n=int(0.01*SR); w=np.ones(len(y)); w[:n]=np.linspace(0,1,n); w[-n:]=np.linspace(1,0,n); y*=w
    u=np.clip(np.round(128+y*127),0,255).astype(np.uint8); out.append((k,t,u))
with open('hlasky.h','w') as f:
    f.write('// Hlášky pro piezo: 8 kHz, 8 bit (128 = ticho). Tomášův hlas, anglicky (Diktafon), zpracováno hlasky_vlastni_en.py.\n#pragma once\n#include <stdint.h>\n')
    for k,t,u in out: f.write(f'// "{t}"\nconst uint8_t HL_{k}[{len(u)}] = {{'+','.join(map(str,u))+'};\n')
    f.write('struct Hlaska { const char* jm; const uint8_t* d; uint32_t n; };\nconst Hlaska HLASKY[] = {\n'+''.join(f'  {{"{k}", HL_{k}, {len(u)}}},\n' for k,t,u in out)+'};\nconst uint8_t HLASEK = sizeof(HLASKY)/sizeof(HLASKY[0]);\n')
    f.write('enum { '+', '.join(f'H_{k.upper()}' for k,t,u in out)+' };\n')
o=wave.open('ukazka.wav','wb'); o.setnchannels(1); o.setsampwidth(1); o.setframerate(SR)
for k,t,u in out: o.writeframes(u.tobytes()+b'\x80'*int(0.5*SR))
o.close(); print(sum(len(u) for *_,u in out)//1024,'kB')
