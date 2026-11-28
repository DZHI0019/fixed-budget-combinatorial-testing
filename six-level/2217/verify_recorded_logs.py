import math,re,pathlib
n=10609
total=0
for i in range(128):
 p=pathlib.Path(f'generic_logs/shard_{i:03d}.log')
 line=p.read_text()
 m=re.search(r'VERIFIED.*?all (\d+) column sets fully cover all (\d+) tuples',line)
 assert m and 'N=2217' in line and 't=3' in line and 'k=10609' in line and 'v=6' in line,(i,line)
 expected=sum(math.comb(n-j-1,2) for j in range(i,n-2,128))
 assert int(m[1])==expected and int(m[2])==216,(i,m.groups(),expected)
 total+=int(m[1])
assert total==math.comb(n,3)
print(f'PASS 128/128 shards; {total:,} triple-column sets; {total*216:,} assignments covered.')
