"""python tools/stutter.py TRACE ... : late pictures in what TMX_PIPE_TRACE wrote (picture, ms since the one before, of it ms for pipelines, translating, joining; pipelines made, joined, replaced)"""
import sys
for n in sys.argv[1:]:
    r=[list(map(float,l.split())) for l in open(n)]; r=[x for x in r if x[0]>5 and len(x)==8]; f=[x[1] for x in r]
    print(f'{n}: {len(r)} pictures; over 25 ms {sum(x>25 for x in f)}, over 50 {sum(x>50 for x in f)}, over 100 {sum(x>100 for x in f)}, longest {max(f):.0f} ms; waiting for shaders {sum(x[2]+x[3]+x[4] for x in r)/1000:.2f} s in all (pipelines {sum(x[2] for x in r)/1000:.2f}, translating {sum(x[3] for x in r)/1000:.2f}, joining {sum(x[4] for x in r)/1000:.2f}); made at the draw {sum(x[5] for x in r):.0f}, joined {sum(x[6] for x in r):.0f}')
    for x in sorted(r,key=lambda x:-x[1])[:6]: print(f'   picture {x[0]:.0f}: {x[1]:.0f} ms, pipelines {x[2]:.0f}, translating {x[3]:.0f}, joining {x[4]:.0f}')
