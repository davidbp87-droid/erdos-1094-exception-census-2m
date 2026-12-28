#!/usr/bin/env python3
"""Adversarial verification, independent of scan.cpp.
1) Direct math.comb + trial division: all 2<=2k<=n<=400.
2) Legendre valuations: the 14 exceptions are exceptions; neighbours are not.
3) Negative controls: mutated lists / pairs must be rejected.
"""
from math import comb
EXC=[(7,3),(13,4),(14,4),(23,5),(44,8),(46,10),(47,10),(47,11),
     (62,6),(74,10),(94,10),(95,10),(241,16),(284,28)]
def primes_upto(N):
    s=[True]*(N+1); s[0]=s[1]=False
    for i in range(2,int(N**.5)+1):
        if s[i]:
            for j in range(i*i,N+1,i): s[j]=False
    return [i for i in range(N+1) if s[i]]
PR=primes_upto(2000)
def is_exc_direct(n,k):
    c=comb(n,k); M=max(k,n//k)
    return all(c%p for p in PR if p<=M)
def vp_binom(n,k,p):
    # Legendre
    def vp_fact(m):
        s=0
        while m: m//=p; s+=m
        return s
    return vp_fact(n)-vp_fact(k)-vp_fact(n-k)
def is_exc_legendre(n,k):
    M=max(k,n//k)
    return all(vp_binom(n,k,p)==0 for p in PR if p<=M)
# 1 direct census n<=400
found=[(n,k) for n in range(4,401) for k in range(2,n//2+1) if is_exc_direct(n,k)]
assert sorted(found)==sorted(EXC), found
print("direct comb census n<=400:",sorted(found))
# 2 Legendre agrees on exceptions and on all n<=500
for n,k in EXC: assert is_exc_legendre(n,k),(n,k)
found2=[(n,k) for n in range(4,501) for k in range(2,n//2+1) if is_exc_legendre(n,k)]
assert sorted(found2)==sorted(EXC)
print("Legendre census n<=500 agrees; 14 exceptions confirmed")
# 3 negative controls
controls=[(62,7),(63,6),(284,27),(285,28),(241,15),(100,10),(2000000,999983)]
for n,k in controls:
    if 2*k<=n: assert not is_exc_legendre(n,k),(n,k)
assert sorted(EXC+[(300,10)])!=sorted(found)
print("negative controls rejected:",controls)
print("PASS")
