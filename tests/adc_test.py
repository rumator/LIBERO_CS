import sys,struct,math
from pathlib import Path
import hashlib
from unicorn import *
from unicorn.arm_const import *
b=open('flash-0x08.bin','rb').read()
assert hashlib.sha256(b).hexdigest()=='d07a0346c046f3e053f263b88f0142416b8a6fdc77689bdce63cb2daacc2c0e5'
u=Uc(UC_ARCH_ARM,UC_MODE_THUMB|UC_MODE_MCLASS)
B=0x08000000
u.mem_map(B,0x30000);u.mem_write(B,b);u.mem_map(0x20000000,0x5000)
def run(a,args,end=0x2ffff-1):
 u.reg_write(UC_ARM_REG_SP,0x20004f00);u.reg_write(UC_ARM_REG_LR,B+end+1)
 for i,x in enumerate(args):u.reg_write(UC_ARM_REG_R0+i,x)
 u.emu_start(B+a+1,B+end,count=200000)
 assert u.reg_read(UC_ARM_REG_PC)==B+end
 return struct.pack('<II',u.reg_read(UC_ARM_REG_R0),u.reg_read(UC_ARM_REG_R1))
def temp(x):
 run(0x2baa2,[0,0,0,0,0x200043d4,x],0x2bb12)
 return int.from_bytes(u.mem_read(0x200043d4,2),'little')
def disp(x,unit):
 u.mem_write(B+0x8010,struct.pack('<I',unit))
 return struct.unpack_from('<f',run(0x1e848,[x]))[0]
if __name__=='__main__':
 for i in [1,4,6]:print(i,struct.unpack('<d',run(0x225f0,[i])))
 for x in [100,1000,10000,21840,32760,40000,50000,60000,65000]:
  t=temp(x);print(x,t,disp(t,0),disp(t,1))
