from adc_test import *
def words(fmt,*args):return struct.unpack('<'+'I'*(struct.calcsize('<'+fmt)//4),struct.pack('<'+fmt,*args))
def call(a,data):
 u.mem_write(0x20004f00,data[16:])
 return struct.unpack('<d',run(a,struct.unpack('<4I',data[:16])))[0]
for mode in [0,1,2]:
 for x in [.01,.25,.5,1.,2.,3.,5.,10.,1e12]:
  y=struct.unpack('<d',run(0x23ad8,words('dII',x,mode,0)))[0]
  assert math.isclose(y,(math.log10 if mode else math.log)(x),rel_tol=1e-14)
for a,fmt in [(0x1f108,'q'),(0x1f122,'Q')]:
 for x in [0,1,2**32-1,2**32,2**54,2**62+5]+([-1,-2**62] if fmt=='q' else [2**64-1]):
  assert struct.unpack('<d',run(a,words(fmt,x)))[0]==float(x)
for seq in [[273.15],[298.15]*4,[265.,288.,300.,311.]]:
 E=83.1446
 s=0
 for t in seq:
  s=call(0x1f190,struct.pack('<ddd',t,s,E))
 sj=sum(math.exp(-E/(.00831446*(t-.05))) for t in seq)
 y=call(0x1f1f6,struct.pack('<IIdd',len(seq),0,s,E))
 exp=-E/.00831446/math.log(sj/len(seq))+.05
 print(seq,s,sj,y,exp)
 assert math.isclose(s,sj,rel_tol=1e-12) and abs(y-exp)<1e-9
