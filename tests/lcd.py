from adc_test import *
import json,itertools
base=0x40002414
u.mem_map(0x40002000,4096)
def lcd(fn,args,s=0):
 u.mem_write(base-12,bytes(4))
 u.mem_write(base,struct.pack('<4Q',*([s]*4)))
 run(fn,args)
 return list(struct.unpack('<4Q',u.mem_read(base,32)))
digits={}
for c in range(256):
 d=[lcd(0x2412c,[c,p]) for p in range(4)]
 assert d==[lcd(0x4084,[c,p]) for p in range(4)]
 if any(sum(d,[])):digits[c]=d
print(list(digits),''.join(chr(c) for c in digits if c<128))
for c in '0123456789-':print(c,[hex(v) for v in digits[ord(c)][0]])
print('8',digits[56])
icons={}
for i in range(10):
 a=lcd(0x24640,[i]);z=lcd(0x246f8,[i],65535)
 assert a==lcd(0x44b4,[i])
 icons[i]=[a,[65535^s for s in z], [65535^s for s in lcd(0x24640,[i],65535)]]
 print(i,icons[i])
for n,dp in [(1,0),(12,1),(-123,2),(-1234,1),(0,2)]:print(n,dp,lcd(0x24588,[n&0xffffffff,dp]))
print('raw')
raw=[]
for i in range(29):
 a=lcd(0x247b8,[1<<i]);assert a==lcd(0x4590,[1<<i])
 raw.append(a)
print(raw[:7],raw[-1])
json.dump(dict(digits=digits,icons=icons,raw=raw),open('map.json','w'))
