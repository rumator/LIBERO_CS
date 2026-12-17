from adc_test import *
for a,start,count,end,handler in [(0x702c,0x7130,0x270,0x32b8,0x32b0),(0x2f0bc,0x2f2b0,0x174,0x43e8,0x43e0)]:
 u.mem_write(0x20000000,bytes([0xa5])*0x4800)
 run(a,[])
 mem=bytes(u.mem_read(0x20000000,0x4800))
 assert mem[:count]==b[start:start+count]
 assert not any(mem[count:end])
 assert mem[end:]==bytes([0xa5])*(0x4800-end)
 assert mem[handler:handler+4]==bytes(4)
 print(hex(a),hex(count),hex(end),'OK')
