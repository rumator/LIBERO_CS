from adc_test import *
def w(f,*x):return struct.unpack('<'+'I'*(struct.calcsize('<'+f)//4),struct.pack('<'+f,*x))
for a,f in [(0x25a50,'dd'),(0x239fc,'ff')]:
 for x in [-12.,-1.,-0.,0.,1.,1.001,12.]:
  for y in [-12.,-1.,-0.,0.,1.,1.001,12.]:
   run(a,w(f,x,y))
   z=u.reg_read(UC_ARM_REG_XPSR)>>28
   assert ((z&6)==2)==(x>y) and bool(z&4)==(x==y)
for a in [0x2d88,0x2355c,0x1b48c]:
 for x in [-100.,0.,1.,3.5,31.,1e10]:
  assert struct.unpack_from('<I',run(a,w('f' if a==0x1b48c else 'd',x)))[0]==max(0,min(2**32-1,int(x)))
for a in [0x2b4e,0x221aa]:
 for x in [-2.,0.,1.5,4.]:
  for i in [0,1,2,7]:assert struct.unpack('<d',run(a,w('dI',x,i)))[0]==x*10**i
for x in [0,1,15,2**32-1]:assert struct.unpack('<d',run(0x2db8,[x]))[0]==float(x)
for x in [0.,1.,-1.,3.5]:
 for y in [0.,-2.,1.25]:
  assert struct.unpack('<d',run(0x2e92,w('dd',x,y)))[0]==x-y
  assert struct.unpack_from('<f',run(0x1b362,w('ff',x,y)))[0]==x+y
print('runtime checks OK')
