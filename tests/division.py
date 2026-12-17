from adc_test import *
for a,n,s in [(0x1cc8,32,1),(0x1cce,32,0),(0x1d93e,32,1),(0x1d944,32,0),(0x3104,64,1),(0x3142,64,0),(0x25752,64,1),(0x25790,64,0)]:
 for x,y in [(0,2),(98,7),(97,7),(2,3),(2**(n-2)+77,199)]+([(-33,7),(21,-4),(-5,-2)] if s else []):
  q=abs(x)//abs(y)*(-1 if x*y<0 else 1);r=x-q*y
  mask=2**n-1
  inp=[(v>>j)&0xffffffff for v in [x,y]for j in range(0,n,32)]
  run(a,inp)
  v=sum(u.reg_read(UC_ARM_REG_R0+i)<<(i*32)for i in range(n//16))
  assert (v&mask,v>>n)==(q&mask,r&mask),(hex(a),x,y,'got',hex(v&mask),hex(v>>n),'expected',hex(q&mask),hex(r&mask))
