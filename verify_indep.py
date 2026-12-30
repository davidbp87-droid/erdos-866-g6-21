import itertools, sys, time
import numpy as np

def gen_masks(N):
    # Independent generation: recursion over distinct b1<...<b6,
    # pruning whenever a pair sum leaves [1,2N]. Bounds: b2>=1 (since
    # b1<=b2-1 and b1+b2>=1) hence b5>=4, b6<=2N-4; b2<=N-4 (since
    # b5>=b2+3,b6>=b2+4, b5+b6<=2N) hence b1>=1-b2>=5-N.
    masks=set(); tuples=0
    b=[]
    def rec(start):
        nonlocal tuples
        if len(b)==6:
            tuples+=1
            m=0
            for i in range(6):
                for j in range(i+1,6):
                    m|=1<<(b[i]+b[j]-1)
            masks.add(m); return
        for x in range(start, 2*N-3):
            ok=True
            for y in b:
                s=x+y
                if s<1 or s>2*N: ok=False; break
            if not ok:
                # sums with smallest b increase with x: if x+b[0]>2N all later fail;
                # if x+b[-1]<1 later x may succeed
                if b and x+b[0]>2*N: break
                continue
            b.append(x); rec(x+1); b.pop()
    rec(5-N)
    return tuples, masks

def find_sextuple(N,A):
    Aset=set(A); b=[]
    def rec(start):
        if len(b)==6: return list(b)
        for x in range(start,2*N-3):
            if all((x+y) in Aset for y in b):
                b.append(x); r=rec(x+1)
                if r: return r
                b.pop()
            elif b and x+b[0]>2*N:
                break
        return None
    return rec(5-N)

def projections(N,masks):
    o=np.empty(len(masks),dtype=np.uint32); e=np.empty(len(masks),dtype=np.uint32)
    for idx,m in enumerate(masks):
        oo=ee=0; mm=m
        while mm:
            lsb=mm&-mm; v=lsb.bit_length()-1; mm-=lsb; a=v+1
            if a&1: oo|=1<<((a-1)//2)
            else: ee|=1<<(a//2-1)
        o[idx]=oo; e[idx]=ee
    return o,e

def sos_intersection(N,keys,vals):
    SZ=1<<N
    I=np.full(SZ,0xFFFFFFFF,dtype=np.uint32)
    np.bitwise_and.at(I,keys,vals)
    for k in range(N):
        bit=1<<k
        I2=I.reshape(-1,bit<<1)
        I2[:,bit:]&=I2[:,:bit]
    return I

_popcount_cache={}
def subsets_of_size(N,q):
    if (N,q) not in _popcount_cache:
        SZ=1<<N
        pc=np.zeros(SZ,dtype=np.uint8)
        for k in range(N):
            pc.reshape(-1,1<<(k+1))[:,1<<k:]+=1
        _popcount_cache[(N,q)]=np.flatnonzero(pc==q)
    return _popcount_cache[(N,q)]

def decide_primal(N,T,c,o,e):
    # missing odds c, evens q=T-N+c; iterate Cprev size c-1
    q=T-N+c; ALL=(1<<N)-1
    Eidx=subsets_of_size(N,q)
    if c==0:
        # A=all odds+E, |E|=q: avoider iff E contains no even projection.
        # SOS over E of indicator that some projection is contained in E.
        SZ=1<<N; hit=np.zeros(SZ,dtype=bool); hit[np.unique(e)]=True
        for k in range(N):
            bit=1<<k; h2=hit.reshape(-1,bit<<1); h2[:,bit:]|=h2[:,:bit]
        good=Eidx[~hit[Eidx]]
        return ('WITNESS',int(good[0])) if len(good) else ('NO_WITNESS',None)
    for Cprev in itertools.combinations(range(N),c-1):
        Cm=sum(1<<i for i in Cprev)
        sel=(o & np.uint32(Cm))==0
        I=sos_intersection(N,e[sel],o[sel])
        inter=I[Eidx]&np.uint32(ALL&~Cm)
        good=np.flatnonzero(inter)
        if len(good):
            Em=int(Eidx[good[0]]); iv=int(inter[good[0]])
            a=(iv&-iv).bit_length()-1
            return ('WITNESS',(Cprev,a,Em))
    return ('NO_WITNESS',None)

def decide_dual(N,T,c,o,e):
    # missing odds c, missing evens d=2N-T-c; iterate Dprev size d-1
    d=2*N-T-c; osz=N-c; ALL=(1<<N)-1
    if d==0:
        return ('NO_WITNESS',None)  # all evens present: b=2,4,6,8,10,12 works (N>=11)
    Oidx=subsets_of_size(N,osz)
    for Dprev in itertools.combinations(range(N),d-1):
        Dm=sum(1<<i for i in Dprev)
        sel=(e & np.uint32(Dm))==0
        J=sos_intersection(N,o[sel],e[sel])
        inter=J[Oidx]&np.uint32(ALL&~Dm)
        good=np.flatnonzero(inter)
        if len(good):
            Om=int(Oidx[good[0]]); iv=int(inter[good[0]])
            a=(iv&-iv).bit_length()-1
            return ('WITNESS',(Dprev,a,Om))
    return ('NO_WITNESS',None)

if __name__=='__main__':
    N=int(sys.argv[1]) if len(sys.argv)>1 else 21
    t0=time.time(); tuples,masks=gen_masks(N)
    print(f'N={N} tuples={tuples} unique_masks={len(masks)} gen_t={time.time()-t0:.2f}',flush=True)
    # hash of sorted masks for comparison with C generator
    import hashlib
    h=hashlib.sha256()
    for m in sorted(masks): h.update(f'{m:x}\n'.encode())
    print('mask_sha256',h.hexdigest(),flush=True)
    if N==21:
        A=[1,2,3,4,5,6,7,8,11,12,13,15,17,19,20,21,23,25,27,29,31,33,35,37,39,40,41,42]
        print('witness28 size',len(A),'sextuple',find_sextuple(N,A),flush=True)
        print('full set sextuple',find_sextuple(N,list(range(1,43))),flush=True)
        for add in range(1,43):
            if add not in A:
                print('witness28+add',add,find_sextuple(N,sorted(A+[add])),flush=True)
    o,e=projections(N,sorted(masks))
    # splits from argv: e.g. p1 p2 d12 ...
    for spec in sys.argv[2:]:
        kind=spec[0]; c=int(spec[1:]); t0=time.time()
        if kind=='p': r=decide_primal(N,29 if N==21 else 28,c,o,e)
        else: r=decide_dual(N,29 if N==21 else 28,c,o,e)
        print(spec,r[0],'t',round(time.time()-t0,2),flush=True)
