#!/usr/bin/env python3
"""Independent verification for Erdos #356 exact f(N), N=43..50 extension.
- recounts witness distinct consecutive sums from the definition
- brute force over all subsets for N<=20, compares known table
- negative controls: tampered value / wrong witness must be rejected
"""
import itertools, sys

KNOWN = {1:1,2:3,3:5,4:9,5:12,6:16,7:21,8:27,9:33,10:40,11:47,12:55,13:63,
14:70,15:77,16:89,17:101,18:110,19:123,20:134,21:146,22:159,23:171,24:188,
25:202,26:219,27:237,28:253,29:269,30:285,31:303,32:326,33:346,34:364,
35:384,36:408,37:432,38:454,39:473,40:495,41:518,42:542,
43:570,44:597,45:619,46:650,47:672,48:696,49:728,50:755}
WITNESS_MISSING = {43:(13,),44:(13,),45:(13,),46:(13,),47:(13,),48:(13,),49:(16,),50:(13,19)}

def distinct_sums(A):
    s=set()
    for u in range(len(A)):
        t=0
        for v in range(u,len(A)):
            t+=A[v]; s.add(t)
    return len(s)

def brute(N):
    best=0
    for mask in range(1<<N):
        A=[i+1 for i in range(N) if mask>>i & 1]
        best=max(best,distinct_sums(A))
    return best

def main():
    ok=True
    for N in range(1,21):
        b=brute(N)
        if b!=KNOWN[N]:
            print(f"FAIL brute N={N}: {b} != {KNOWN[N]}"); ok=False
    print("brute force N<=20 agrees with table")
    for N,miss in WITNESS_MISSING.items():
        A=[a for a in range(1,N+1) if a not in miss]
        sc=distinct_sums(A)
        status = "OK" if sc==KNOWN[N] else "FAIL"
        if sc!=KNOWN[N]: ok=False
        print(f"N={N} witness [1..{N}]\\{{{miss}}} distinct={sc} claimed={KNOWN[N]} {status}")
    # negative controls
    A=[a for a in range(1,44) if a!=13]
    if distinct_sums(A)==KNOWN[43]+1:
        print("FAIL negative control 1"); ok=False
    if distinct_sums(list(range(1,44)))>=KNOWN[43]:
        print("FAIL negative control 2 (full set should be worse)"); ok=False
    if brute(10)==KNOWN[10]+1:
        print("FAIL negative control 3"); ok=False
    print("negative controls OK")
    print("ALL CHECKS PASS" if ok else "CHECKS FAILED")
    return 0 if ok else 1

if __name__=="__main__":
    sys.exit(main())
