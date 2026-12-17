from pathlib import Path
from adc_test import b as flash
import collections, re
root=Path(__file__).resolve().parents[1]
p=root/'exports'
m=bytearray(len(flash))
import csv,json,hashlib
out=root/'analysis'
def tab(n):return list(csv.reader((out/('LIBERO_'+n+'.csv')).open(encoding='utf-8-sig'),delimiter=';'))[1:]
B=0x8000000
def word(a):return int.from_bytes(flash[a-B:a-B+4],'little')
def read(n):return [l.split('\t')for l in (p/('LIBERO_'+n+'.tsv')).read_text().splitlines()]
F={int(a,16):f for a,f,n,w in read('functions')}
by={v:k for k,v in F.items()}
S={int(a,16):(int(n),f,s)for a,n,f,s in read('listing')}
M={int(a,16):s for a,s,*_ in read('meta')}

cursor=B
for first,last,length,kind,note in tab('memory'):
 assert int(first,16)==cursor and int(last,16)==cursor+int(length)-1
 m[cursor-B:cursor-B+int(length)]=bytes([{'Thumb':1,'data':2,'unassigned':0}[kind]])*int(length)
 cursor+=int(length)
assert cursor==B+len(flash)
from adc_test import u,run,UC_ARM_REG_R0,UC_ARM_REG_PC,UC_HOOK_MEM_READ
assert len(F)==len(by)==len(M)==905 and len(S)==46454
assert hashlib.sha256(flash).hexdigest()=='d07a0346c046f3e053f263b88f0142416b8a6fdc77689bdce63cb2daacc2c0e5'
assert bytes(u.mem_read(B,len(flash)))==flash
seen=[]
def mem(cpu,access,addr,size,val,user):
 if B<=addr<B+len(flash):seen.append((addr,size))
u.hook_add(UC_HOOK_MEM_READ,mem)
cases=tab('switch')
assert len(cases)==len({(a,j)for a,f,j,*_ in cases})==377
assert {int(a,16) for a,*_ in cases}=={a for a,(_,_,s)in S.items()if s.startswith('add pc')}
for a,f,j,slot,v,d in cases:
 a=int(a,16);d=int(d,16)
 start=next(x for x in (a-4,a-6)if S[x][2].startswith('adr'))
 ld=next(S[x][2]for x in range(start,a,2)if S[x][2].startswith('ldr'))
 r=int(ld[-2]);seen.clear()
 u.reg_write(UC_ARM_REG_R0+r,int(j))
 u.emu_start(start+1,B+len(flash),count=(a-start)//2+1)
 assert u.reg_read(UC_ARM_REG_PC)==d and S[d][1]==f and seen==[(int(slot,16),2 if 'h ' in ld else 1)],(a,j,d,seen)
print('switch ok')
zero={};rows=[]
for a,(n,f,s) in S.items():
 if '[0x' not in s:continue
 t=int(s.split('[')[1][:-1],16)
 assert B<=t<B+len(flash) and not t%4
 seen.clear();u.emu_start(a+1,B+len(flash),count=1)
 val=u.reg_read(UC_ARM_REG_R0+int(s.split(' ')[1][1]))
 if s.startswith('ldr'):
  assert val==word(t) and seen==[(t,4)] and m[t-B:t-B+4]==b'\x02'*4
  desc='literal32'
 else:
  assert val==t and not seen and s.startswith('adr')
  desc='address'
  if not m[t-B]:
   zero.setdefault(t,[]).append(a);desc='empty string'
 rows.append([f'{a:08x}',f,s,f'{t:08x}',f'{val:08x}',desc])
assert len(rows)==2706 and len(zero)==6 and sum(map(len,zero.values()))==15
for t in zero:
 assert word(t)==0
 dst=0x20000200;size=dst+64
 u.mem_write(dst,b'\xa5'*80);seen.clear()
 if t in (B+0x6d74,B+0x2e78c):
  run(0x1bde if t<B+0x18000 else 0x286b6,[t,dst,size])
  assert u.mem_read(dst,3)==b'\x02\x03\xa5' and u.mem_read(size,2)==b'\x02\x00'
 elif t==B+0x1dfb0:
  assert run(0x1d7f4,[dst,t])[:4]==bytes(4) and u.mem_read(dst,2)==b'\0\xa5'
 else:assert run(0x1d904,[t])[:4]==bytes(4)
 assert {z for z in seen if t<=z[0]<t+4}=={(t,1)},(hex(t),seen[:12])
assert rows==tab('pc_refs')
print('pc refs',len(rows),'empty strings',list(map(hex,zero)))
for a,f,l,v,_ in tab('mmio'):
 assert S[int(a,16)][1]==f and int(l,16)==int(S[int(a,16)][2].split('[')[1][:-1],16) and word(int(l,16))==int(v,16)
for im,t,k,src,raw,to,sig in tab('usb_callbacks'):
 assert word(int(src,16))==int(raw,16)==int(to,16)+1 and sig.replace('unsigned int','uint').replace(' ','')==M[int(to,16)].replace(' ','')
print('mmio',len(tab('mmio')),'callbacks',len(tab('usb_callbacks')))
from pages import crc
for lo,hi in [(0,0x8000),(0x8000,0x8300),(0x8300,0x8d00),(0x18000,0x30000)]:
 assert crc(flash[lo:hi-4])==word(B+hi-4)
for base in [B,B+0x18000]:
 assert word(base)%8==0 and 0x20000000<word(base)<=0x20005000
 for a in range(base+4,base+192,4):
  v=word(a)
  if v:assert v&1 and v-1 in F and (v<B+0x18000)==(base==B)
data=json.loads((root/'viewers/code.html').read_text(encoding="utf8").split("const db=",1)[1].split(", el=id=>",1)[0])
audit=tab('live23_audit')
assert len(audit)==len(data)==len(tab('stack'))==905
assert [[a[2:],f,n,w] for a,area,f,n,w,*_ in audit]==read('functions')
assert len({r[1]for r in tab('stack')})==905
assert sum(int(r[5])for r in tab('stack'))==3
pseudo=(p/'LIBERO_live23_pseudo.c').read_text().split('/* @')[1:]
assert len(pseudo)==905
for body,(a,f,n,w) in zip(pseudo,read('functions')):
 head,c=body.split('*/',1)
 assert head.strip().split()==[a,f,w]
 item=data[a]
 assert item[:3]==[f,n,w] and item[5]==M[int(a,16)] and item[6]==c.strip()
 assert re.search(r'\b'+re.escape(f)+r'\s*\(',M[int(a,16)]) and re.search(r'\b'+re.escape(f)+r'\s*\(',c)
 assert ('WARNING:' in c)==(w=='WARN')
 for line in item[7].splitlines():
  x,b,op=line.split(maxsplit=2);x=int(x,16)
  assert S[x]==(len(b)//2,f,op) and flash[x-B:x-B+len(b)//2].hex()==b
assert sum(len(row[7].splitlines())for row in data.values())==len(S)
assert sum(row[8].count('loads the address of an empty string')for row in data.values())==15
assert sum(int(r[2])for r in tab('stack'))==len(S)
print('metadata and CRC ok')
import capstone as cs, csv, hashlib
dis=cs.Cs(cs.CS_ARCH_ARM,cs.CS_MODE_THUMB|cs.CS_MODE_MCLASS)
def norm(s):
 s=s.replace(' ','').replace('#','').replace('ip','r12').replace('sb','r9').replace('sl','r10').replace('fp','r11')
 return re.sub(r'0x[0-9a-f]+',lambda m:str(int(m[0],16)),s)
issues=collections.defaultdict(list);counts=collections.Counter()
for l in (p/'LIBERO_listing.tsv').read_text().splitlines():
 a,n,f,i=l.split('\t');k=int(a[3:],16);z=next(dis.disasm(flash[k:k+4],int(a,16),count=1));o,_,g=i.partition(' ');t=z.mnemonic
 assert z.size==int(n) and {'bcc':'blo','bcs':'bhs','ldmia':'ldm','stmia':'stm'}.get(o,o)==t
 c=z.op_str
 g=g.replace(',#0x0]',']')
 if o=='rsbs' and c.endswith(', #0'):c=c[:-4]
 if o=='muls' and c.split(', ')[-1]==c.split(', ')[0]:c=c.rsplit(', ',1)[0]
 if o=='dsb' and c=='sy':c='#0xf'
 if o=='ldr' and '[0x' in g or o=='adr':
  adr=int(g.split('[')[1][:-1],16)
  imm=int(c.split('#')[1].strip(']'),0)if '#' in c else 0
  assert adr==((int(a,16)+4)&~3)+imm and g.split(',')[0]==c.split(',')[0]
  counts['pc_rel']+=1
 elif norm(g)!=norm(c):issues[o].append((a,g,c))
 else:counts['matched']+=1
print(counts,[(o,len(v),v[0]) for o,v in issues.items()])
assert not issues and sum(counts.values())==46454
L=[x.split('\t')for x in (p/'LIBERO_listing.tsv').read_text().splitlines()]
F=[x.split('\t')for x in (p/'LIBERO_functions.tsv').read_text().splitlines()]
ops={a:s for a,z,f,s in L};own={a:f for a,z,f,s in L}
size=collections.Counter();coverage=bytearray(len(flash))
for name in ['listing','data']:
 for line in (p/('LIBERO_'+name+'.tsv')).read_text().splitlines():
  a,n,*rest=line.split('\t');k=int(a,16)-0x8000000
  if not 0<=k<len(flash):continue
  n=int(n);assert n>0 and k+n<=len(flash) and not any(coverage[k:k+n]),a
  coverage[k:k+n]=bytes([1 if name=='listing' else 2])*n
  if name=='listing':size[rest[0]]+=n
assert coverage==m
names={a:f for a,f,z,w in F}
assert len(names)==len(set(names.values()))==905
for a,f,z,w in F:assert size[f]==int(z) and own[a]==f
raw=[tuple(l.split('\t'))for l in (p/'LIBERO_calls.tsv').read_text().splitlines()]
C=set(raw)
bl={(a,f,s[-8:]) for a,z,f,s in L if s.startswith('bl ')}
assert len(raw)==len(C)==3903
assert len(bl)==3956 and len(bl-C)==93 and len(C-bl)==40
assert all(f==own[t] for a,f,t in bl-C)
assert all(f!=own[t] and t in names for a,f,t in bl&C)
assert all(ops[a].split()[0] in ('b','bx','blx')for a,f,t in C-bl)
assert len({a for a,f,t in C-bl})==39
print('raw edges',len(C),'cross-function BL',len(C&bl),'internal BL',len(bl-C),'other',len(C-bl))

