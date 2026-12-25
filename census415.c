/* Erdős #415: strict ordering patterns of phi in windows of length k=4..7,
   windows phi(s)..phi(s+k-1) with s+k-1<=N. Pattern = rank tuple (0=smallest).
   Segmented phi sieve; sliding pairwise-comparison bitmasks per k. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int KMAX=7;
typedef struct{int k,pairs;int *shift;int *code;int *first;long distinct;long strict;int fact;} Pat;
static int pairidx(int k,int i,int j){int idx=0;for(int a=0;a<k;a++)for(int b=a+1;b<k;b++){if(a==i&&b==j)return idx;idx++;}return -1;}
int main(int argc,char**argv){
 long N=atol(argv[1]);
 Pat P[8];
 for(int k=4;k<=KMAX;k++){
   Pat *p=&P[k]; p->k=k; p->pairs=k*(k-1)/2; p->fact=1; for(int i=2;i<=k;i++)p->fact*=i;
   int SZ=1<<p->pairs; p->shift=malloc(SZ*sizeof(int)); p->code=malloc(SZ*sizeof(int));
   int SZc=1; for(int i=0;i<k;i++)SZc*=k; p->first=calloc(SZc,sizeof(int)); p->distinct=0;p->strict=0;
   for(int mask=0;mask<SZ;mask++){
     int nm=0; /* pairs among positions 1..k-1 become 0..k-2 */
     for(int i=1;i<k;i++)for(int j=i+1;j<k;j++) if(mask>>pairidx(k,i,j)&1) nm|=1<<pairidx(k,i-1,j-1);
     p->shift[mask]=nm;
     /* rank code if mask is a total order */
     int rank[7]={0},ok=1;
     for(int i=0;i<k;i++)for(int j=i+1;j<k;j++){ if(mask>>pairidx(k,i,j)&1) rank[j]++; else rank[i]++; }
     for(int i=0;i<k;i++)for(int j=i+1;j<k;j++) if(rank[i]==rank[j]) ok=0;
     int code=0; for(int i=0;i<k;i++)code=code*k+rank[i];
     p->code[mask]=ok?code:-1;
   }
 }
 /* primes to N (segmented phi needs every prime divisor, incl. primes in block) */
 char *comp=calloc(N/2+1,1); int *primes=malloc((N/10+100)*sizeof(int)); int npr=0;
 primes[npr++]=2;
 for(long i=3;i<=N;i+=2)if(!comp[i/2]){primes[npr++]=i;if(i*i<=N)for(long j=i*i;j<=N;j+=2*i)comp[j/2]=1;}
 free(comp);
 const long B=10000000;
 int *phi=malloc((B+KMAX)*sizeof(int));
 int carry[7]={0}; /* phi values for positions < block start, last up to 6 */
 long masks[8]={0},tiemasks[8]={0}; int started[8]={0};
 long checkpoints[]={1000,10000,100000,1000000,2000000,10000000,100000000,200000000,1000000000L};
 for(long lo=1;lo<=N;lo+=B){
   long hi=lo+B-1; if(hi>N)hi=N; long len=hi-lo+1;
   for(long i=0;i<len;i++)phi[i]=lo+i;
   for(int pi=0;pi<npr&&primes[pi]<=hi;pi++){long pr=primes[pi]; long start=(lo+pr-1)/pr*pr; if(start<pr)start=pr;
     for(long j=start;j<=hi;j+=pr) phi[j-lo]-=phi[j-lo]/pr;}
   if(lo==1)phi[0]=1;
   /* stream values with carry prefix */
   for(long pos=lo;pos<=hi;pos++){
     int v=phi[pos-lo];
     for(int k=4;k<=KMAX;k++){
       if(pos<k) continue;
       if(!started[k]){
         /* build window phi(pos-k+1..pos) from carry+current: only happens pos==k, values phi[0..k-1] if lo==1 */
         int vals[7]; for(int i=0;i<k;i++)vals[i]=phi[pos-k+1-lo+i];
         long mask=0,tie=0;
         for(int i=0;i<k;i++)for(int j=i+1;j<k;j++){int id=pairidx(k,i,j); if(vals[i]<vals[j])mask|=1L<<id; else if(vals[i]==vals[j])tie|=1L<<id;}
         masks[k]=mask;tiemasks[k]=tie;started[k]=1;
       }else{
         masks[k]=P[k].shift[masks[k]]; tiemasks[k]=P[k].shift[tiemasks[k]];
         /* compare positions 0..k-2 (values pos-k+1..pos-1) with new v */
         for(int i=0;i<k-1;i++){
           long q=pos-k+1+i; int qv = (q>=lo)?phi[q-lo]:carry[q-(lo-6)];
           int id=pairidx(k,i,k-1);
           if(qv<v)masks[k]|=1L<<id; else if(qv==v)tiemasks[k]|=1L<<id;
         }
       }
       if(!tiemasks[k]){P[k].strict++; int code=P[k].code[masks[k]];
         if(code>=0&&!P[k].first[code]){P[k].first[code]=pos;P[k].distinct++;}}
     }
     for(int c=0;c<sizeof(checkpoints)/sizeof(long);c++) if(pos==checkpoints[c]){
       printf("checkpoint N=%ld distinct:",pos); for(int k=4;k<=KMAX;k++)printf(" k%d=%ld/%d",k,P[k].distinct,P[k].fact); printf("\n");fflush(stdout);}
   }
   /* save last 6 phi values */
   for(int i=0;i<6;i++){long q=hi-5+i; carry[i]=(q>=lo)?phi[q-lo]:carry[q-(lo-6)];}
 }
 for(int k=4;k<=KMAX;k++){
   printf("k=%d distinct=%ld/%d strictwindows=%ld\n",k,P[k].distinct,P[k].fact,P[k].strict);
   /* list patterns sorted by first occurrence, then missing */
   int SZc=1;for(int i=0;i<k;i++)SZc*=k;
   /* collect codes that are valid rank tuples */
   for(int code=0;code<SZc;code++){
     int r[7],tmp=code,seen=0; for(int i=k-1;i>=0;i--){r[i]=tmp%k;tmp/=k;}
     for(int i=0;i<k;i++)seen|=1<<r[i]; if(seen!=(1<<k)-1)continue;
     printf("pattern k=%d ",k); for(int i=0;i<k;i++)printf("%d",r[i]);
     if(P[k].first[code])printf(" first_end=%d first_start=%d\n",P[k].first[code],P[k].first[code]-k+1);
     else printf(" MISSING\n");
   }
 }
 return 0;}
