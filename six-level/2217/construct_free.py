"""Modified cyclotomic grid construction with freely assigned zero fibres."""
import argparse,gzip,hashlib
from pathlib import Path
from generate import progression_rows,coordinate_maps
P=103;V=6
def make(path, removed, fill):
    maps=coordinate_maps()
    log=[0]*P
    for j in range(P-1):log[pow(5,j,P)]=j%6
    correction=list(progression_rows())
    def rows():
        for s in range(6):yield bytes([s])*(P*P)
        for block,coord in enumerate(maps[:3]):
            for g in range(6):
                for shift in range(P):
                    table=bytes((log[(x-shift)%P]+g)%6 for x in range(P))
                    row=bytearray(coord.translate(table.ljust(256,b'\0')))
                    for i,q in enumerate(coord):
                        if q==shift:row[i]=fill[block*6+g][maps[3][i]]
                    yield bytes(row)
        for i,row in enumerate(correction):
            if i not in removed:yield maps[3].translate(row.ljust(256,b'\0'))
    digit=bytes.maketrans(bytes(range(V)),b'012345')
    digest=hashlib.sha256();count=0
    with path.open('xb') as raw,gzip.GzipFile(filename='',mode='wb',fileobj=raw,mtime=0,compresslevel=6) as out:
        for row in rows():
            count+=1;digest.update(row)
            buf=bytearray(b','*(2*len(row)));buf[::2]=row.translate(digit);buf[-1]=10;out.write(buf)
    print(f'{count} x {P*P}; raw SHA256 {digest.hexdigest()}')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('path',type=Path);p.add_argument('--solution',type=Path);a=p.parse_args()
    if a.solution:
        lines=a.solution.read_text().splitlines();assert lines[0]=='# 0'
        removed=list(map(int,lines[1].split()));fill=[bytes(map(int,s)) for s in lines[2:]]
    else:
        removed=[0,120,240];R=list(progression_rows());fill=[R[removed[g]] for g in range(3) for _ in range(6)]
    assert len(fill)==18 and all(len(x)==103 for x in fill) and len(set(removed))==len(removed)
    make(a.path,set(removed),fill)
