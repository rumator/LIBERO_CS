from adc_test import *
import datetime
for x in [0,1,946684800,951782400,1609459200,1709164800,1800000000]:
 u.mem_write(0x20004f00,bytes(4));t=0x20004500
 r=run(0x257fc,[t,0,x,0])
 k=struct.unpack('<9i',u.mem_read(t,36));print(x,k)
for x in [-12.,-1.,-0.,0.,1.,1.001,12.]:
 for y in [-12.,-1.,-0.,0.,1.,1.001,12.]:
  run(0x1fd24,struct.unpack('<II',struct.pack('<ff',x,y)))
  z=u.reg_read(UC_ARM_REG_XPSR)>>28
  assert ((z&6)==2)==(y>x) and bool(z&4)==(x==y)
print('f32 reverse flags OK')
