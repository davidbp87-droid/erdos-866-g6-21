#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
// Decide split: missing odds C, |C|=c, evens E, |E|=q=T-N+c, A=(odds\C) union E, |A|=T.
// For each Cprev size c-1, I[E]=intersection of odd-projections o_i over masks
// with e_i subset E and o_i disjoint Cprev (SOS DP over E). Witness iff
// I[E] has a bit outside Cprev (that bit completes C), for some |E|=q.
static int N,T,Cpar,Q,nm;
static uint32_t *oprojs,*eprojs,*Iarr;
static void checkpoint(int idx,int total,double elapsed,const char*status){
 char tmp[128];snprintf(tmp,sizeof tmp,"checkpoint-sos-%d-%d-%d.tmp",N,T,Cpar);
 FILE*f=fopen(tmp,"w");if(!f)return;
 fprintf(f,"{\"N\":%d,\"T\":%d,\"c\":%d,\"q\":%d,\"done_Cprev\":%d,\"total_Cprev\":%d,\"elapsed_cpu\":%.3f,\"status\":\"%s\"}\n",N,T,Cpar,Q,idx,total,elapsed,status);
 fclose(f);
 char dst[128];snprintf(dst,sizeof dst,"checkpoint-sos-%d-%d-%d.json",N,T,Cpar);
 rename(tmp,dst);
}
int main(int argc,char**argv){
 N=atoi(argv[1]);T=atoi(argv[2]);Cpar=atoi(argv[3]);
 Q=T-N+Cpar;
 if(Cpar<1||Q<0||Q>N){printf("bad params\n");return 1;}
 char cmd[64];snprintf(cmd,sizeof cmd,"./gen %d -1",N);
 FILE*p=popen(cmd,"r");char buf[64];size_t cap=1<<20;nm=0;
 oprojs=malloc(cap*4);eprojs=malloc(cap*4);
 while(fgets(buf,sizeof buf,p)){
   if(nm==(int)cap){cap*=2;oprojs=realloc(oprojs,cap*4);eprojs=realloc(eprojs,cap*4);}
   uint64_t m=strtoull(buf,NULL,16);uint32_t o=0,e=0;
   while(m){int v=__builtin_ctzll(m);m&=m-1;int a=v+1;
     if(a&1)o|=1u<<((a-1)/2);else e|=1u<<(a/2-1);}
   oprojs[nm]=o;eprojs[nm]=e;nm++;
 }
 pclose(p);
 int SZ=1<<N;uint32_t ALL=(N==32?0xFFFFFFFFu:((1u<<N)-1));
 Iarr=malloc((size_t)SZ*4);
 printf("N=%d T=%d c=%d q=%d masks=%d SZ=%d\n",N,T,Cpar,Q,nm,SZ);fflush(stdout);
 clock_t start=clock();
 int cprev=Cpar-1;
 // enumerate Cprev subsets size cprev of N odds
 uint32_t comb=(cprev==0)?0:((1u<<cprev)-1);
 long long total=0;{ // binom
   long long num=1,den=1;for(int i=0;i<cprev;i++){num*=N-i;den*=i+1;}total=num/den;
 }
 long long idx=0;
 while(1){
   idx++;
   memset(Iarr,0xFF,(size_t)SZ*4);
   for(int i=0;i<nm;i++)if((oprojs[i]&comb)==0)Iarr[eprojs[i]]&=oprojs[i];
   // SOS subset intersection
   for(int k=0;k<N;k++){
     int bit=1<<k;int step=bit<<1;
     for(int base=0;base<SZ;base+=step){
       uint32_t*dst=Iarr+base+bit;uint32_t*src=Iarr+base;
       for(int mask=0;mask<bit;mask++)dst[mask]&=src[mask];
     }
   }
   // enumerate E size Q
   uint32_t E=(Q==0)?0:((1u<<Q)-1);int found=0;uint32_t foundE=0,foundBit=0;
   while(1){
     uint32_t inter=Iarr[E]&ALL&~comb;
     if(inter){found=1;foundE=E;foundBit=__builtin_ctz(inter);break;}
     if(Q==0)break;
     uint32_t cbit=E&-E;uint32_t r=E+cbit;if(r==0||r>=(uint32_t)SZ)break;
     E=(((r^E)>>2)/cbit)|r;if(E>=(uint32_t)SZ)break;
   }
   double elapsed=(double)(clock()-start)/CLOCKS_PER_SEC;
   if(found){
     uint32_t C=comb|(1u<<foundBit);
     printf("WITNESS split c=%d Cprev_idx=%lld missing_odds:",Cpar,idx);
     for(int i=0;i<N;i++)if(C>>i&1)printf(" %d",2*i+1);
     printf(" evens:");for(int i=0;i<N;i++)if(foundE>>i&1)printf(" %d",2*(i+1));
     printf("\nA:");
     for(int a=1;a<=2*N;a++){
       int in=0;
       if(a&1)in=!((C>>((a-1)/2))&1);else in=(foundE>>(a/2-1))&1;
       if(in)printf(" %d",a);
     }
     printf("\nelapsed_cpu %.2f\n",elapsed);fflush(stdout);
     checkpoint(idx,total,elapsed,"witness");
     return 0;
   }
   if(idx%20==0||idx==total){
     printf("done Cprev %lld/%lld elapsed_cpu %.2f\n",idx,total,elapsed);fflush(stdout);
     checkpoint(idx,total,elapsed,"running");
   }
   if(cprev==0)break;
   uint32_t cbit=comb&-comb;uint32_t r=comb+cbit;if(r==0||r>=(uint32_t)SZ)break;
   comb=(((r^comb)>>2)/cbit)|r;if(comb>=(uint32_t)SZ)break;
 }
 double elapsed=(double)(clock()-start)/CLOCKS_PER_SEC;
 printf("NO_WITNESS split c=%d q=%d elapsed_cpu %.2f\n",Cpar,Q,elapsed);fflush(stdout);
 checkpoint(total,total,elapsed,"no_witness");
 return 0;
}
