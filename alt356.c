// Independent second implementation: choose elements DESCENDING.
// State: chosen sequence a1<...<ak (all > current i), its prefix sums
// pref[t]=a1+..+at, and cnt[] over distinct consecutive sums.
// Prepending x<i... (x is new smallest): new consecutive sums are
// x (alone) and x+pref[t] for t=1..k, plus old sums. Undo on backtrack.
// Usage: alt356 N lowerbound
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,best;
static int cnt[4096],distinct;
static int pref[64]; // pref[1..k]
static long long nodes;
static int prefix_sum_small[128]; // sum 1..i
static void dfs(int i,int k,int total){
  nodes++;
  if(i==0){
    if(distinct>best){best=distinct;printf("alt new best %d\n",best);fflush(stdout);}
    return;
  }
  int K=k+i; // can still add all of 1..i
  if(distinct + (K*(K+1)/2 - k*(k+1)/2) <= best) return;
  if(total + prefix_sum_small[i] <= best) return;
  // include i (prepend)
  {
    int added=0;
    if(cnt[i]==0){distinct++;added++;}
    cnt[i]++;
    for(int t=1;t<=k;t++){int d=i+pref[t]; if(cnt[d]==0){distinct++;added++;} cnt[d]++;}
    int oldpref[64]; memcpy(oldpref,pref,sizeof pref);
    for(int t=k;t>=1;t--)pref[t+1]=pref[t]+i;
    pref[1]=i;
    dfs(i-1,k+1,total+i);
    memcpy(pref,oldpref,sizeof pref);
    cnt[i]--;
    for(int t=1;t<=k;t++)cnt[i+oldpref[t]]--;
    distinct-=added;
  }
  // exclude i
  {
    int K2=k+(i-1);
    if(distinct + (K2*(K2+1)/2 - k*(k+1)/2) > best && total+prefix_sum_small[i-1]>best)
      dfs(i-1,k,total);
  }
}
int main(int argc,char**argv){
  N=atoi(argv[1]); best=atoi(argv[2]);
  prefix_sum_small[0]=0; for(int i=1;i<=N;i++)prefix_sum_small[i]=prefix_sum_small[i-1]+i;
  dfs(N,0,0);
  printf("ALT N=%d best=%d nodes=%lld\n",N,best,nodes);
  return 0;
}
