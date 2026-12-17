from adc_test import *
from pathlib import Path
import csv,re,math
p=Path(__file__).resolve().parents[1]/'exports'
functions={0x1fd24:('f',True),0x239fc:('f',False),0x23aa4:('d',True),0x25a50:('d',False)}
for a,(fmt,rev) in functions.items():
 vals=[-1e18,-101.,-1.,-0.,0.,1.,1.001,87.,1e18]
 for x in vals:
  for y in vals:
   data=struct.pack('<'+2*fmt,x,y);x1,y1=struct.unpack('<'+2*fmt,data)
   regs=struct.unpack('<'+'I'*(len(data)//4),data)
   run(a,regs)
   assert all(u.reg_read(UC_ARM_REG_R0+j)==w for j,w in enumerate(regs))
   flags=u.reg_read(UC_ARM_REG_XPSR)>>28
   if rev:x1,y1=y1,x1
   assert bool(flags&2)==(x1>=y1) and bool(flags&4)==(x1==y1),(hex(a),x,y,flags)
print('324 finite register comparisons OK')
rows=[]
ls=[l.split('\t')for l in (p/'LIBERO_listing.tsv').read_text().splitlines()]
for i,(ad,n,f,s) in enumerate(ls):
 if not s.startswith('bl '):continue
 a=int(s[5:],16)-B
 if a not in functions:continue
 fmt,rev=functions[a];branch,_,_,op=ls[i+1];m,dst=op.split()
 assert (m,rev)in [('bhi',True),('bcc',False),('bcs',False)]
 op1,op2=('r0','r1')if fmt=='f'else ('r1:r0','r3:r2')
 cond=op1+(' >= 'if m=='bcs'else ' < ')+op2
 note='Finite '+('float'if fmt=='f'else 'double')+' inputs: branch if '+cond+'. Uses APSR from '+s[3:]+'. Operand bits preserved.'
 rows.append((ad,branch,f,s[3:],m,dst,note))
assert len(rows)==20
with open('LIBERO_float_branches.csv','w',encoding='utf-8-sig',newline='')as w:
 wr=csv.writer(w,delimiter=';');wr.writerow('call branch function compare opcode target condition'.split());wr.writerows(rows)
for enabled in (0,1):
 for x in [-5.,1.,2.,3.,5.]:
  u.mem_write(0x20000000,struct.pack('<Iff',enabled,1.,3.))
  point=struct.pack('<fIIII',x,1,2,3,4)
  u.mem_write(0x20000100,point);u.mem_write(0x20000200,bytes([0xa5])*24)
  run(0x1f998,[0x20000000,0x20000100,0x20000200])
  assert u.mem_read(0x20000200,24)==struct.pack('<f',min(3.,max(1.,x))if enabled else x)+point[4:]+bytes([0xa5])*4
print('10 plot clamp tests OK')
coef=(0.0011,0.00023,8.5e-8)
u.mem_write(0x20000000,struct.pack('<ddd',*coef))
for x in [-1.,0.,0.005,0.01,0.1,1.,100.,1e4,1e6]:
 y=math.log(max(x,0.01));ref=1/(coef[0]+coef[1]*y+coef[2]*y**3)
 actual=struct.unpack('<d',run(0x22568,struct.unpack('<III',struct.pack('<dI',x,0x20000000))))[0]
 assert math.isclose(actual,ref,rel_tol=1e-12),(x,actual,ref)
print('9 Steinhart-Hart tests OK')
