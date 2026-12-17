import struct
from pathlib import Path
b=Path('flash-0x08.bin').read_bytes()
def crc(data):
 acc=0xffffffff
 for word, in struct.iter_unpack('<I',data):
  acc^=word
  for _ in range(32):acc=((acc<<1) ^ (0x4c11db7 if acc>>31 else 0))&0xffffffff
 return acc
ok=blank=other=0
for i in range(220):
 p=b[0x9000+i*256:0x9100+i*256]
 if not any(p):blank+=1
 elif p[:4]==bytes.fromhex('01a555aa') and crc(p[:252])==int.from_bytes(p[252:],'little'):ok+=1
 else:other+=1
print('valid',ok,'blank',blank,'other',other)
assert (ok,blank,other)==(4,216,0)
