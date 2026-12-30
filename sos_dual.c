#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
// Dual split decision: missing odds C, |C|=c; missing evens D, |D|=d=2N-T-c.
// A=(odds\C) union (evens\D), |A|=T. For each Dprev size d-1,
// J[O]=intersection of even-projections e_i over masks with o_i subset O
// and e_i disjoint Dprev (SOS DP over O). Witness iff J[O] has a bit
// outside Dprev (that bit completes D), for some |O|=N-c.
static int N,T,Cpar,Dpar,OSZ,nm;
static uint32_t *oprojs,*eprojs,*Jarr;
static void checkpoint(int idx,int total,double elapsed,const char*status){
 char tmp[128];snprintf(tmp,sizeof tmp,"checkpoint-sosdual-%d-%d-%d.tmp",N,T,Cpar);
 FILE*f=fopen(tmp,"w");if(!f)return;
 fprintf(f,"{\"N\":%d,\"T\":%d,\"c\":%d,\"d\":%d,\"done_Dprev\":%d,\"total_Dprev\":%d,\"elapsed_cpu\":%.3f,\"status\":\"%s\"}\n",N,T,Cpar,Dpar,idx,total,elapsed,status);
 fclose(f);
 char dst[128];snprintf(dst,sizeof dst,"checkpoint-sosdual-%d-%d-%d.json",N,T,Cpar);
 rename(tmp,dst);
}
int main(int argc,char**argv){
 N=atoi(argv[1]);T=atoi(argv[2]);Cpar=atoi(argv[3]);
 Dpar=2*N-T-Cpar;OSZ=N-Cpar;
 if(Dpar<1||OSZ<0||OSZ>N){printf("bad params d=%d osz=%d\n",Dpar,OSZ);return 1;}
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
 int SZ=1<<N;uint32_t ALL=(1u<<N)-1;
 Jarr=malloc((size_t)SZ*4);
 printf("DUAL N=%d T=%d c=%d d=%d |O|=%d masks=%d SZ=%d\n",N,T,Cpar,Dpar,OSZ,nm,SZ);fflush(stdout);
 clock_t start=clock();
 int dprev=Dpar-1;
 uint32_t comb=(dprev==0)?0:((1u<<dprev)-1);
 long long total=1;{long long num=1,den=1;for(int i=0;i<dprev;i++){num*=N-i;den*=i+1;}total=num/den;}
 long long idx=0;
 while(1){
   idx++;
   memset(Jarr,0xFF,(size_t)SZ*4);
   for(int i=0;i<nm;i++)if((eprojs[i]&comb)==0)Jarr[oprojs[i]]&=eprojs[i];
   for(int k=0;k<N;k++){
     int bit=1<<k;int step=bit<<1;
     for(int base=0;base<SZ;base+=step){
       uint32_t*dst=Jarr+base+bit;uint32_t*src=Jarr+base;
       for(int mask=0;mask<bit;mask++)dst[mask]&=src[mask];
     }
   }
   uint32_t O=(OSZ==0)?0:((1u<<OSZ)-1);int found=0;uint32_t foundO=0,foundBit=0;
   while(1){
     uint32_t inter=Jarr[O]&ALL&~comb;
     if(inter){found=1;foundO=O;foundBit=__builtin_ctz(inter);break;}
     if(OSZ==0)break;
     uint32_t cbit=O&-O;uint32_t r=O+cbit;if(r==0||r>=(uint32_t)SZ)break;
     O=(((r^O)>>2)/cbit)|r;if(O>=(uint32_t)SZ)break;
   }
   double elapsed=(double)(clock()-start)/CLOCKS_PER_SEC;
   if(found){
     uint32_t D=comb|(1u<<foundBit);
     printf("WITNESS dual c=%d Dprev_idx=%lld missing_evens:",Cpar,idx);
     for(int i=0;i<N;i++)if(D>>i&1)printf(" %d",2*(i+1));
     printf(" odds:");for(int i=0;i<N;i++)if(foundO>>i&1)printf(" %d",2*i+1);
     printf("\nA:");
     for(int a=1;a<=2*N;a++){
       int in=0;
       if(a&1)in=(foundO>>((a-1)/2))&1;else in=!((D>>(a/2-1))&1);
       if(in)printf(" %d",a);
     }
     printf("\nelapsed_cpu %.2f\n",elapsed);fflush(stdout);
     checkpoint(idx,total,elapsed,"witness");
     return 0;
   }
   if(idx%20==0||idx==total){
     printf("done Dprev %lld/%lld elapsed_cpu %.2f\n",idx,total,elapsed);fflush(stdout);
     checkpoint(idx,total,elapsed,"running");
   }
   if(dprev==0)break;
   uint32_t cbit=comb&-comb;uint32_t r=comb+cbit;if(r==0||r>=(uint32_t)SZ)break;
   comb=(((r^comb)>>2)/cbit)|r;if(comb>=(uint32_t)SZ)break;
 }
 double elapsed=(double)(clock()-start)/CLOCKS_PER_SEC;
 printf("NO_WITNESS dual c=%d d=%d elapsed_cpu %.2f\n",Cpar,Dpar,elapsed);fflush(stdout);
 checkpoint(total,total,elapsed,"no_witness");
 return 0;
}
