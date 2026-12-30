#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
// usage: gen N [target]  -> CNF to stdout if target>0 else stats
// vars 1..2N = x_a. Sequential counter for sum>=target.
// Forbidden: for each 6 distinct integers b, distinct pairwise sums S subset [1,2N]: clause OR_{s in S} -x_s
static int cmp64(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return (x>y)-(x<y);}
int main(int argc,char**argv){
 int N=atoi(argv[1]); int M=2*N; int target=argc>2?atoi(argv[2]):0;
 size_t cap=1<<20,n=0; uint64_t *masks=malloc(cap*sizeof(uint64_t));
 int c[6]; c[0]=0;
 for(c[1]=1;c[1]<=M;c[1]++)for(c[2]=c[1]+1;c[2]<=M;c[2]++)for(c[3]=c[2]+1;c[3]<=M;c[3]++)
 for(c[4]=c[3]+1;c[4]<=M;c[4]++)for(c[5]=c[4]+1;c[5]<=M;c[5]++){
   int ps[15],idx=0,lo=1<<30,hi=-1;
   for(int i=0;i<6;i++)for(int j=i+1;j<6;j++){int p=c[i]+c[j];ps[idx++]=p;if(p<lo)lo=p;if(p>hi)hi=p;}
   if(hi-lo>M-1)continue;
   for(int t=1-lo;t<=M-hi;t++){
     if(t&1)continue;
     uint64_t mask=0;
     for(int i=0;i<15;i++)mask|=1ULL<<(t+ps[i]-1);
     if(n==cap){cap*=2;masks=realloc(masks,cap*sizeof(uint64_t));}
     masks[n++]=mask;
   }
 }
 qsort(masks,n,sizeof(uint64_t),cmp64);
 size_t u=0; for(size_t i=0;i<n;i++) if(i==0||masks[i]!=masks[i-1]) masks[u++]=masks[i];
 if(!target){printf("N=%d tuples=%zu unique_masks=%zu\n",N,n,u);return 0;}
 if(target==-1){for(size_t i=0;i<u;i++)printf("%llx\n",(unsigned long long)masks[i]);return 0;}
 // sequential counter vars: s[i][j] i=0..M-1, j=0..target-1  (at least j+1 among first i+1)
 int base=M; int nvar=M+M*target;
 // clauses count approx compute: forbidden u + counter ~ M*target*3
 printf("p cnf %d %zu\n",nvar,u+(size_t)M*target*4+target);
 for(size_t i=0;i<u;i++){uint64_t m=masks[i];for(int a=0;a<M;a++)if(m>>a&1ULL)printf("-%d ",a+1);printf("0\n");}
 // Sinz sequential counter for sum <= K where K=M-target, applied to y_a = not x_a
 int K=M-target;
 // s(i,j) i in [0,M-2], j in [0,K-1]: at least j+1 of y_0..y_i true
 #define S(i,j) (base+(i)*K+(j)+1)
 #define Y(a) (-(a+1))  // literal y_a true means x_a false; in clause, y_a is -x_a i.e. literal -(a+1); not y_a is (a+1)
 if(K==0){for(int a=0;a<M;a++)printf("%d 0\n",a+1);return 0;}
 // i=0
 printf("%d %d 0\n",1,S(0,0)); // y0 -> s00  : (not y0 or s00) = (x0 or s00) literal 1
 for(int j=1;j<K;j++)printf("-%d 0\n",S(0,j));
 for(int i=1;i<M-1;i++){
   printf("%d %d 0\n",i+1,S(i,0));
   printf("-%d %d 0\n",S(i-1,0),S(i,0));
   for(int j=1;j<K;j++){
     printf("%d -%d %d 0\n",i+1,S(i-1,j-1),S(i,j)); // y_i & s(i-1,j-1) -> s(i,j)
     printf("-%d %d 0\n",S(i-1,j),S(i,j));
   }
   printf("%d -%d 0\n",i+1,S(i-1,K-1)); // y_i & s(i-1,K-1) forbidden
 }
 // last i=M-1
 printf("%d -%d 0\n",M,S(M-2,K-1));
 return 0;
}
