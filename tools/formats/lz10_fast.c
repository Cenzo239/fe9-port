#include <stddef.h>
#include <string.h>
/* returns decompressed size or -1 */
long lz10(const unsigned char* d, size_t n, unsigned char* out, size_t cap){
  if(n<4||d[0]!=0x10) return -1;
  size_t size=d[1]|d[2]<<8|d[3]<<16, pos=4, o=0;
  if(size==0){ if(n<8) return -1; size=d[4]|d[5]<<8|d[6]<<16|(size_t)d[7]<<24; pos=8; }
  if(size>cap) return -2;
  while(o<size){ if(pos>=n) return -1; unsigned f=d[pos++];
    for(int b=0;b<8&&o<size;b++){
      if(f&(0x80>>b)){ if(pos+1>=n) return -1; unsigned b0=d[pos],b1=d[pos+1]; pos+=2;
        size_t len=(b0>>4)+3, dist=((b0&15)<<8|b1)+1; if(dist>o) return -1;
        for(size_t i=0;i<len&&o<size;i++){out[o]=out[o-dist];o++;}
      } else { if(pos>=n) return -1; out[o++]=d[pos++]; } } }
  return (long)size; }

/* LZ10 compression: greedy longest match over the last 4096 bytes (hash chains on 3-byte
   prefixes). out needs n + n/8 + 16 bytes. Returns the compressed size. */
#include <stdlib.h>
long lz10c(const unsigned char* d, size_t n, unsigned char* out){
  size_t o=0, p=0; out[o++]=0x10; out[o++]=n&255; out[o++]=(n>>8)&255; out[o++]=(n>>16)&255;
  enum{HB=16, W=4096, MAXL=18, CHAIN=256};
  long* head=malloc(sizeof(long)<<HB); long* prev=malloc(sizeof(long)*(n?n:1));
  for(size_t i=0;i<((size_t)1<<HB);i++) head[i]=-1;
  #define H(i) ((((unsigned)d[i]<<16)|((unsigned)d[i+1]<<8)|d[i+2])*2654435761u>>(32-HB))
  size_t ins=0; /* positions < ins are in the hash table */
  while(p<n){ size_t fo=o++; unsigned char f=0;
    for(int b=0;b<8&&p<n;b++){
      while(ins<p){ if(ins+2<n){unsigned h=H(ins); prev[ins]=head[h]; head[h]=(long)ins;} ins++; }
      size_t bl=0, bd=0;
      if(p+2<n){ long c=head[H(p)]; int k=0;
        while(c>=0 && p-(size_t)c<=W && k++<CHAIN){
          size_t dist=p-(size_t)c; if(dist>=1){ size_t l=0, mx=n-p<MAXL?n-p:MAXL;
            while(l<mx && d[c+l]==d[p+l]) l++;
            if(l>bl){bl=l;bd=dist; if(l==MAXL) break;} }
          c=prev[c]; } }
      if(bl>=3){ f|=0x80>>b; size_t v=bd-1; out[o++]=(unsigned char)(((bl-3)<<4)|(v>>8)); out[o++]=v&255; p+=bl; }
      else out[o++]=d[p++];
    }
    out[fo]=f; }
  free(head); free(prev); return (long)o; }

/* font_trace.py blur(): the same sums in the same order as its numpy version, so the same bits.
   No fused multiply-add: numpy rounds after the multiplication. a: h x w floats; k: r + 1 weights,
   the centre last; tmp: w + 2r floats; mid, out: h x w. */
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif
/* o[x] = c[x] * k[r] + sum over i of k[i] * (P(i)[x] + Q(i)[x]); BLK sums at a time stay in registers */
#define BLK 32
#define WSUM(o, c, P, Q) do{ long x=0; \
    for(;x+BLK<=w;x+=BLK){ float t[BLK]; const float* e=(c)+x; \
      for(int j=0;j<BLK;j++) t[j]=k[r]*e[j]; \
      for(long i=0;i<r;i++){ const float *p=(P)+x, *q=(Q)+x; float g=k[i]; \
        for(int j=0;j<BLK;j++){ float u=p[j]+q[j]; float m=g*u; t[j]=t[j]+m; } } \
      memcpy((o)+x,t,sizeof t); } \
    for(;x<w;x++){ float t=k[r]*(c)[x]; \
      for(long i=0;i<r;i++){ float u=(P)[x]+(Q)[x]; float m=k[i]*u; t=t+m; } \
      (o)[x]=t; } }while(0)
/* AVX2 where the processor has it: the same additions and products, eight at a time */
#if defined(__x86_64__) && defined(__GNUC__)
#include <cpuid.h>
#define AVX2 __attribute__((target("avx2")))
static int has_avx2(void){
  static int is=-1; unsigned a,b,c,d,lo,hi;
  if(is<0){ int y=0;
    if(__get_cpuid(1,&a,&b,&c,&d)&&(c>>27&1)&&(c>>28&1)){
      __asm__ volatile("xgetbv":"=a"(lo),"=d"(hi):"c"(0));
      if((lo&6)==6&&__get_cpuid_count(7,0,&a,&b,&c,&d)) y=b>>5&1; }
    is=y; }
  return is; }
#define BOTH(name, params, args) \
  AVX2 static void name##_avx2 params { name##_any args; } \
  static void name##_base params { name##_any args; } \
  static void name##_go params { if(has_avx2()) name##_avx2 args; else name##_base args; }
#else
#define BOTH(name, params, args) static void name##_go params { name##_any args; }
#endif
#define INL static inline __attribute__((always_inline)) void

/* one row down the columns / one row along itself */
INL col_any(const float* a, long h, long w, const float* k, long r, long y, float* o){
  #define ROW(j) (a+w*((j)<0?0:(j)>=h?h-1:(j)))
  WSUM(o, ROW(y), ROW(y-r+i), ROW(y+r-i));
  #undef ROW
}
INL line_any(const float* b, long w, const float* k, long r, float* tmp, float* o){
  for(long x=0;x<r;x++){ tmp[x]=b[0]; tmp[r+w+x]=b[w-1]; }
  memcpy(tmp+r,b,(size_t)w*sizeof(float));
  WSUM(o, tmp+r, tmp+i, tmp+2*r-i); }
INL blur_any(const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out){
  for(long y=0;y<h;y++) col_any(a,h,w,k,r,y,mid+w*y);   /* down the columns, edge rows repeated */
  for(long y=0;y<h;y++) line_any(mid+w*y,w,k,r,tmp,out+w*y); }
BOTH(blur, (const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out), (a,h,w,k,r,tmp,mid,out))
void fe9_blur(const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out){
  blur_go(a,h,w,k,r,tmp,mid,out); }

/* font_trace.py solve(): one step, the same bits as its numpy version. f: the level set, gh x gw
   cells of 16 x 16; os: n pictures of gh x gw at the offsets at (y, x); the pictures from, from + 3, ...
   k1, r1 / k2, r2: the weights of the two blurs; tmp: 8 * (gh * gw * 256 + 1024) floats */
#define G 16
/* a cell's sum as numpy adds: 16 in a row pairwise, the rows one after the other */
INL cell_row_any(const float* s, long gw, float* e){
  for(long c=0;c<gw;c++){ const float* p=s+G*c; float t[8];
    for(int j=0;j<8;j++) t[j]=p[j]+p[8+j];
    e[c]+=((t[0]+t[1])+(t[2]+t[3]))+((t[4]+t[5])+(t[6]+t[7])); } }
INL cells_any(const float* u, long gh, long gw, long dy, long dx, float* line, float* o){
  long h=gh*G, w=gw*G;
  for(long c=0;c<gh*gw;c++) o[c]=0;
  for(long y=0;y<h;y++){
    const float* s=u+w*(((y+dy)%h+h)%h); long x0=(dx%w+w)%w;
    if(x0){ memcpy(line,s+x0,(size_t)(w-x0)*sizeof(float)); memcpy(line+w-x0,s,(size_t)x0*sizeof(float)); s=line; }
    cell_row_any(s,gw,o+y/G*gw); }
  for(long c=0;c<gh*gw;c++) o[c]=o[c]/256.0f; }
/* line_any for a row with equal values in each cell, only where there is one in reach */
INL cells_line_any(const float* b, long gw, const float* k, long r, float* tmp, float* o){
  long w=gw*G, n=(r+G-1)/G;
  for(long x=0;x<r;x++){ tmp[x]=b[0]; tmp[r+w+x]=b[w-1]; }
  memcpy(tmp+r,b,(size_t)w*sizeof(float));
  for(long c=0;c<gw;c++){ int any=0; float t[G]; const float* e=tmp+r+G*c;
    for(long i=c-n<0?0:c-n;i<=c+n&&i<gw;i++) any|=b[i*G]!=0.0f;
    if(!any){ for(int j=0;j<G;j++) o[G*c+j]=0.0f; continue; }
    for(int j=0;j<G;j++) t[j]=k[r]*e[j];
    for(long i=0;i<r;i++){ const float *p=e-r+i, *q=e+r-i; float g=k[i];
      for(int j=0;j<G;j++){ float u=p[j]+q[j]; float m=g*u; t[j]=t[j]+m; } }
    memcpy(o+G*c,t,sizeof t); } }
INL solve_any(float* f, const float* os, const long long* at, long n, long from, long gh, long gw, float edge, float gain,
              float dead, const float* k1, long r1, const float* k2, long r2, float* tmp){
  long h=gh*G, w=gw*G, N=h*w, m=0, cell=gh*gw;
  float *u=tmp, *c=u+N, *mid=c+N, *out=mid+N, *line=out+N, *E=line+w+2*(r1+r2)+64, *R;
  int one=n==1&&!at[0]&&!at[1];
  for(long y=0;y<h;y++){ const float* a=f+w*y; float* b=one?line:u+w*y;
    for(long x=0;x<w;x++){ float t=0.5f+a[x]*16.0f/edge; t=t<0.0f?0.0f:t; b[x]=t>1.0f?1.0f:t; }
    if(one){ if(!y) memset(E,0,(size_t)cell*sizeof(float)); cell_row_any(b,gw,E+y/G*gw); } }
  long long sy[32], sx[32];
  for(long p=n>1?from:0;p<n&&m<32;p+=n>1?3:n,m++){
    float* e=E+m*cell; sy[m]=at[2*p]; sx[m]=at[2*p+1];
    if(one) for(long i=0;i<cell;i++) e[i]=e[i]/256.0f; else cells_any(u,gh,gw,(long)sy[m],(long)sx[m],line,e);
    for(long i=0;i<cell;i++){ float d=os[p*cell+i]-e[i], q=(d<0?-d:d)-dead; q=q>0.0f?q:0.0f; e[i]=d<0?-q:q; } }
  if(one){
    /* One picture: row by row with only the rows in use in the cache. The first blur has equal
       columns in a cell and goes down one of each; most cells have no difference left, and what
       has none in reach stays 0. Row d of the second blur needs the rows up to d + r2 of c. */
    long keep=2*r2+1; float *row=out, *o=mid, *b=mid+w, *q=mid+2*w, *v=mid+3*w;
    for(long y=0,d=0;d<h;y++){
      if(y<h){
        long lo=(y-r1<0?0:y-r1)/G, hi=(y+r1>=h?h-1:y+r1)/G; int any=0;
        const float* a=f+w*y; float* e=row+w*(y%keep);
        for(long i=lo*gw;i<(hi+1)*gw;i++) any|=E[i]!=0.0f;
        if(!any) for(long x=0;x<w;x++){ float t=a[x]; t=t<-1.0f?-1.0f:t; e[x]=t>1.0f?1.0f:t; }
        else {
          for(long x=0;x<gw;x++) o[x]=k1[r1]*E[y/G*gw+x];
          for(long i=0;i<r1;i++){ long A=y-r1+i, B=y+r1-i; A=A<0?0:A; B=B>=h?h-1:B;
            const float *P=E+A/G*gw, *Q=E+B/G*gw; float g=k1[i];
            for(long x=0;x<gw;x++){ float u_=P[x]+Q[x]; float z=g*u_; o[x]=o[x]+z; } }
          for(long x=0;x<gw;x++) for(int g=0;g<G;g++) b[x*G+g]=o[x];
          cells_line_any(b,gw,k1,r1,line,q);
          for(long x=0;x<w;x++){ float t=a[x]+gain*q[x]; t=t<-1.0f?-1.0f:t; e[x]=t>1.0f?1.0f:t; } } }
      if(y>=r2){
        #define ROW(j) (row+w*(((j)<0?0:(j)>=h?h-1:(j))%keep))
        const float *k=k2; long r=r2;
        WSUM(v, ROW(d), ROW(d-r+i), ROW(d+r-i));
        #undef ROW
        line_any(v,w,k2,r2,line,f+w*d); d++; } }
    return;
  }
  {                                  /* the pictures' median */
    R=E+m*cell;
    for(long y=0;y<h;y++){ int same=y>0;
      for(long p=0;p<m;p++) if((((y-sy[p])%G)+G)%G==0) same=0;
      if(same){ memcpy(c+y*w,c+(y-1)*w,(size_t)w*sizeof(float)); continue; }
      for(long p=0;p<m;p++){ const float* e=E+p*cell+(((y-sy[p])%h+h)%h)/G*gw; float* o=R+p*w;
        for(long x=0;x<w;x++) o[x]=e[(((x-sx[p])%w+w)%w)/G]; }
      for(long a=0;a<m;a++) for(long b=a&1;b+1<m;b+=2){ float *A=R+b*w, *B=R+(b+1)*w;
        for(long x=0;x<w;x++){ float s=A[x], t=B[x]; A[x]=s<t?s:t; B[x]=s<t?t:s; } }
      const float *A=R+(m-1)/2*w, *B=R+m/2*w; float* o=c+y*w;
      if(m&1) memcpy(o,B,(size_t)w*sizeof(float)); else for(long x=0;x<w;x++) o[x]=(A[x]+B[x])/2.0f; }
    for(long y=0;y<h;y++) col_any(c,h,w,k1,r1,y,mid+w*y); }
  for(long y=0;y<h;y++) line_any(mid+w*y,w,k1,r1,line,out+w*y);
  for(long i=0;i<N;i++){ float t=f[i]+gain*out[i]; t=t<-1.0f?-1.0f:t; c[i]=t>1.0f?1.0f:t; }
  blur_any(c,h,w,k2,r2,line,mid,f); }
BOTH(solve, (float* f, const float* os, const long long* at, long n, long from, long gh, long gw, float edge, float gain,
             float dead, const float* k1, long r1, const float* k2, long r2, float* tmp),
     (f,os,at,n,from,gh,gw,edge,gain,dead,k1,r1,k2,r2,tmp))
void fe9_solve(float* f, const float* os, const long long* at, long n, long from, long gh, long gw, float edge, float gain,
               float dead, const float* k1, long r1, const float* k2, long r2, float* tmp){
  solve_go(f,os,at,n,from,gh,gw,edge,gain,dead,k1,r1,k2,r2,tmp); }
/* solve()'s last step: the sum, added as numpy does, of 0.5 + (b - mid) * crisp cut to 0..1 */
static float level(const float* b, long n, float mid, float crisp){
  #define AT(i) (at_=0.5f+(b[i]-mid)*crisp, at_=at_<0.0f?0.0f:at_, at_>1.0f?1.0f:at_)
  float at_;
  if(n<8){ float s=0.0f; for(long i=0;i<n;i++) s+=AT(i); return s; }
  if(n<=128){ float r[8]; long i=8; for(int j=0;j<8;j++) r[j]=AT(j);
    for(;i<n-n%8;i+=8) for(int j=0;j<8;j++) r[j]+=AT(i+j);
    float s=((r[0]+r[1])+(r[2]+r[3]))+((r[4]+r[5])+(r[6]+r[7]));
    for(;i<n;i++) s+=AT(i);
    return s; }
  #undef AT
  long m=n/2; m-=m%8;
  return level(b,m,mid,crisp)+level(b+m,n-m,mid,crisp); }
float fe9_level(const float* b, long n, float mid, float crisp){ return level(b,n,mid,crisp); }
#undef G
#undef AVX2

#include "mathfast.c"   /* the mod builder's matrices and animations */
