// Exact f(N) Erdos 356: max distinct consecutive sums over subsets of [1,N].
// DFS ascending elements; bitset counts of differences of partial sums.
// Usage: bb356 N lowerbound [prefix_mask_bits prefix_len]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,best,bestmask[64];
static int cnt[4096];
static int distinct;
static int p[64]; // partial sums, p[0]=0
static int chosen[64];
static long long nodes;
static int suffix_sum[128];
static void dfs(int i,int k,int sum){
  nodes++;
  if(i>N){
    if(distinct>best){best=distinct;memcpy(bestmask,chosen,sizeof chosen);
      printf("new best %d missing:",best);
      int in[64]={0}; for(int t=0;t<k;t++)in[chosen[t]]=1;
      for(int t=1;t<=N;t++)if(!in[t])printf(" %d",t);
      printf("\n");fflush(stdout);}
    return;
  }
  int r=N-i+1;
  // pairs bound
  int K=k+r;
  int pairs_bound=distinct + ((K+1)*K/2 - (k+1)*k/2);
  if(pairs_bound<=best)return;
  // sum bound: all distinct sums <= total sum max
  if(sum+suffix_sum[i]<=best)return;
  // bound: distinct + sum over future elements of (max new diffs) but capped by values > current distinct range?
  // try include i first (witnesses are dense)
  {
    int np=sum+i; int added[64]; int na=0;
    for(int t=0;t<=k;t++){int d=np-p[t]; if(cnt[d]==0){distinct++;added[na++]=d;} cnt[d]++;}
    p[k+1]=np; chosen[k]=i;
    dfs(i+1,k+1,np);
    for(int t=0;t<=k;t++)cnt[np-p[t]]--;
    distinct-=na;
  }
  // exclude i: bound with r-1 remaining
  {
    int K2=k+(r-1);
    int pb=distinct + ((K2+1)*K2/2 - (k+1)*k/2);
    if(pb>best && sum+suffix_sum[i+1]>best) dfs(i+1,k,sum);
  }
}
int main(int argc,char**argv){
  N=atoi(argv[1]); best=atoi(argv[2]);
  suffix_sum[N+2]=0; for(int i=N;i>=1;i--)suffix_sum[i]=suffix_sum[i+1]+i;
  p[0]=0;
  if(argc>4){
    // prefix decisions for elements 1..L given as bitmask (bit i-1 = include i)
    int L=atoi(argv[4]); long long mask=atoll(argv[3]);
    int k=0,sum=0;
    for(int i=1;i<=L;i++)if(mask>>(i-1)&1){
      int np=sum+i;
      for(int t=0;t<=k;t++){int d=np-p[t]; if(cnt[d]==0)distinct++; cnt[d]++;}
      p[k+1]=np; chosen[k]=i; k++; sum=np;
    }
    dfs(L+1,k,sum);
  }else dfs(1,0,0);
  printf("N=%d best=%d nodes=%lld\n",N,best,nodes);
  return 0;
}
