from adc_test import *
from pathlib import Path
import csv,hashlib
orig=Path('.')
e=(orig/'0x0808.bin').read_bytes()
assert hashlib.sha256(e).hexdigest()=='c37bda76f941d5ff625a7571c6f06a60d53dec1753c3ec01c380f54a11a8c288'
assert hashlib.sha256(b).hexdigest()=='d07a0346c046f3e053f263b88f0142416b8a6fdc77689bdce63cb2daacc2c0e5'
E=0x20004378;S=0x20003df0;M=0x20000000;N=0x8080000
for a in [0x40007000,0x40010000,0x40002000,0x40021000]:u.mem_map(a,4096)
u.mem_map(N,8192);u.mem_write(N,e);u.mem_protect(N,8192,UC_PROT_READ)
u.mem_protect(B,len(b),UC_PROT_READ|UC_PROT_EXEC)
def val(a):return int.from_bytes(u.mem_read(a,4),'little')
def put(a,v):u.mem_write(a,struct.pack('<I',v))
def crc(data):
 acc=0xffffffff
 for word, in struct.iter_unpack('<I',data):
  acc^=word
  for _ in range(32):acc=((acc<<1) ^ (0x4c11db7 if acc>>31 else 0))&0xffffffff
 return acc
assert val(N)==0xffff0000 and val(N+0xd08)==4 and val(N+0xd0c)==3
assert crc(e[0xc00:0xd7c])==val(N+0xd7c)
def hook(cpu,pc,n,_):
 a=pc-B
 r=u.reg_read(UC_ARM_REG_R0);t=u.reg_read(UC_ARM_REG_R1)
 if a in [0x2aeb0,0x2b730,0x24bf4,0x24bd0,0x1e27e,0x26eea,0x25c70,0x25c46,0x23054]:raise AssertionError(hex(a))
 if a in [0x202b8,0x1e95c,0x22d64,0x2b108,0x2b1a4,0x22ecc,0x23090,0x230e4,0x203f8,0x27b64,0x287b4]:trace.append(hex(a));return
 if a==0x20004:
  assert N+0xc00<=r<N+0xd80;put(r,t)
 elif a==0x20238:u.reg_write(UC_ARM_REG_R0,crc(bytes(u.mem_read(r,t))))
 elif a==0x22d30:u.reg_write(UC_ARM_REG_R0,int(usb))
 elif a==0x24534:display.append(bytes(u.mem_read(r,4)).decode().strip())
 elif a in [0x22676,0x1f788]:u.reg_write(UC_ARM_REG_R0,0)
 elif a==0x22640:u.reg_write(UC_ARM_REG_R0,0);u.reg_write(UC_ARM_REG_R1,0)
 elif a not in [0x280a4,0x281b0,0x280ca,0x2409c,0x24640,0x246f8,0x240b6,0x24794,0x24a18,0x23230,0x232d4,0x1f85c,0x1b4bc,0x1b4fe,0x22ff0,0x23010,0x1eb00,0x1fd9c,0x2b6a4,0x1e6e4,0x2566c,0x25ee8,0x263a8,0x25e88,0x26714,0x1ea84,0x26a68,0x26a8e,0x25694]:return
 u.reg_write(UC_ARM_REG_PC,u.reg_read(UC_ARM_REG_LR))
u.hook_add(UC_HOOK_CODE,hook)
initial_cpu=u.context_save()
def power():
 global usb
 u.context_restore(initial_cpu)
 for base in (0x40007000,0x40010000,0x40002000,0x40021000):u.mem_write(base,bytes(4096))
 usb=False;u.mem_write(M,bytes(0x5000));run(0x2f0bc,[]);run(0x1e268,[]);assert (val(S),val(S+4))==(4,3)
 run(0x2b59c,[]);assert display[-1]=='STOP' and u.mem_read(E+1,1)[0]==17
def tick():
 run(0x2a3fa,[],0x2aad0)
 assert val(S) in (4,5)
def press(long):
 put(0x40010408,1);run(0x23090,[])
 if long:
  put(0x40007c00,2);run(0x230e4,[])
  assert not (val(E)&2)
  run(0x23090,[])
  assert not (val(E)&2)
 else:run(0x23090,[])
def cable(x):
 global usb
 usb=x;run(0x22ecc,[]);tick()
rows=[]
for scenario in ['USB','short','long','long with USB','held across connection','double long','USB repeated','long during PDF','short during PDF','reboot','USB bus reset','MSC transport reset']:
 u.mem_write(N,e);display=[];trace=[];power()
 if scenario in ('long','double long','short'):press(scenario!='short');tick()
 if scenario=='double long':press(True);tick()
 if scenario=='long with USB':press(True)
 if scenario=='held across connection':put(0x40010408,1);run(0x23090,[])
 if scenario=='reboot':power()
 cable(True)
 if scenario=='held across connection':put(0x40007c00,2);run(0x230e4,[]);run(0x23090,[]);tick()
 if scenario.endswith('during PDF'):press(scenario.startswith('long'));tick()
 if scenario in ('USB bus reset','MSC transport reset'):
  dev=M+0x2000;bot=M+0x2800
  put(dev+0x214,B+0x2f30c);put(dev+0x218,bot);put(bot+8,7)
  if scenario=='USB bus reset':
   run(0x27b64,[dev]);assert val(dev+0x218)==0 and val(dev+0x1fc)&255==1
  else:
   run(0x287b4,[dev]);assert val(bot+8)==256
  tick()
 if scenario=='USB repeated':cable(False);cable(True)

 assert val(S)==5 and display[-1]=='PDF' and '0x202b8' in trace
 assert val(M+0x14)==1
 run(0x203f8,[M+0x1000,0x24,1])
 size=val(M+8);connected_state=val(S)
 assert size==512 and val(N+0xd08)==connected_state==5 and val(N+0xd0c)==3
 assert crc(bytes(u.mem_read(N+0xc00,0x17c)))==val(N+0xd7c)
 cable(False);assert val(S)==val(N+0xd08)==4 and val(N+0xd0c)==3 and display[-1]=='STOP'
 assert crc(bytes(u.mem_read(N+0xc00,0x17c)))==val(N+0xd7c) and '0x203f8' in trace
 rows.append([scenario,' > '.join(display),size,connected_state,val(S),' '.join(trace)])
 print(rows[-1][:3])
assert bytes(u.mem_read(B,len(b)))==b and (orig/"0x0808.bin").read_bytes()==e and (orig/"flash-0x08.bin").read_bytes()==b
with open('LIBERO_original_STOP.csv','w',encoding='utf-8-sig',newline='')as f:
 w=csv.writer(f,delimiter=';');w.writerow('scenario display block_size usb_state unplug_state trace_offsets'.split());w.writerows(rows)
