from adc_test import *
for a in [0x3104,0x3142,0x25752,0x25790]:
 t=0x319e if a<0x8000 else 0x257ec
 hits=[]
 u.ctl_flush_tb()
 h=u.hook_add(UC_HOOK_CODE,lambda cpu,addr,size,data:hits.append(addr),begin=B+t,end=B+t)
 for x,y in [(9,7),(7,7),(5,7)]:
  assert int.from_bytes(run(a,[x,1,y,1]),'little')==int(x>=y)
 assert len(hits)==3,(a,hits)
 u.hook_del(h)
 print(hex(a),hex(t),len(hits))
