import gzip,hashlib,sys
from pathlib import Path
raw=bytearray(); n=0
with gzip.open(sys.argv[1],'rb') as f:
 for line in f:
  values=line.rstrip(b'\n').split(b',')
  assert len(values)==10609 and all(x in (b'0',b'1',b'2',b'3',b'4',b'5') for x in values)
  raw.extend(int(x) for x in values);n+=1
assert n==2217
formal=Path('lean-matrix.u8').read_bytes()
assert len(formal)==2217*10609 and formal==raw
assert hashlib.sha256(formal).hexdigest()=='be35148b13f2f01a041657717cab772bcb4a94b872b0d4d04a0cbed5eabd5d5b'
print('PASS: byte-for-byte identity with published matrix:',len(formal),'cells; SHA-256',hashlib.sha256(formal).hexdigest())
