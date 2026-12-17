from runtime_test import *
for a,f in [(0x23a50,'d'),(0x26ad0,'f')]:
 for x in [-1e19,-1.,-0.,0.,1.,1.001,12.,4294967296.,1e19,1e20]:
  inp=w(f,x);y=struct.unpack('<'+f,struct.pack('<'+len(inp)*'I',*inp))[0]
  r=struct.unpack('<Q',run(a,inp))[0]
  print(hex(a),x,r)
  assert r==min(2**64-1,max(0,int(y)))
