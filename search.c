#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static uint64_t rngstate;
static uint64_t rnd64(void){rngstate^=rngstate<<13;rngstate^=rngstate>>7;rngstate^=rngstate<<17;return rngstate;}
static int n,N;
static int seq[64];
static int sumcnt[100000];
static long nodes,node_limit;
static int found; static int bestdepth;
static void dfs(int k){
  if(found||nodes>node_limit) return;
  nodes++;
  if(k>bestdepth){bestdepth=k; printf("depth %d nodes %ld seq:",k,nodes); for(int i=0;i<k;i++)printf(" %d",seq[i]); printf("\n"); fflush(stdout);}
  if(k==n){found=1;return;}
  int lo=(k?seq[k-1]+1:1);
  int hi=N-(n-k-1);
  int cand[256]; int nc=0;
  for(int v=lo;v<=hi;v++){
    int s=v; int ok=1;
    if(sumcnt[s]) ok=0;
    for(int i=k-1;i>=0&&ok;i--){s+=seq[i]; if(sumcnt[s]) ok=0;}
    if(ok) cand[nc++]=v;
  }
  /* order: shuffle then stable sort by descending value with noise */
  for(int i=nc-1;i>0;i--){int j=rnd64()%(i+1);int t=cand[i];cand[i]=cand[j];cand[j]=t;}
  for(int ci=0;ci<nc;ci++){
    int v=cand[ci]; seq[k]=v;
    int s=v; sumcnt[s]++;
    for(int i=k-1;i>=0;i--){s+=seq[i];sumcnt[s]++;}
    dfs(k+1);
    if(found) return;
    s=v; sumcnt[s]--;
    for(int i=k-1;i>=0;i--){s+=seq[i];sumcnt[s]--;}
    if(nodes>node_limit) return;
  }
}
int main(int argc,char**argv){
  n=argc>1?atoi(argv[1]):32; N=argc>2?atoi(argv[2]):92;
  uint64_t seed=argc>3?strtoull(argv[3],0,10):1;
  node_limit=argc>4?atol(argv[4]):10000000;
  int restarts=argc>5?atoi(argv[5]):20;
  for(int r=0;r<restarts;r++){
    rngstate=seed*1000003ULL+r*2654435761ULL+77;
    memset(sumcnt,0,sizeof(sumcnt)); nodes=0; found=0; bestdepth=0;
    dfs(0);
    printf("restart %d nodes %ld found %d bestdepth %d\n",r,nodes,found,bestdepth); fflush(stdout);
    if(found){printf("SEQUENCE:"); for(int i=0;i<n;i++)printf(" %d",seq[i]); printf("\n"); return 0;}
  }
  return 1;
}
