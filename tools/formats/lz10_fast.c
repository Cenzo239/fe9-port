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
void fe9_blur(const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out){
  #define ROW(j) (a+w*((j)<0?0:(j)>=h?h-1:(j)))
  for(long y=0;y<h;y++)                                /* down the columns, edge rows repeated */
    WSUM(mid+w*y, ROW(y), ROW(y-r+i), ROW(y+r-i));
  #undef ROW
  for(long y=0;y<h;y++){                               /* along the rows */
    const float* b=mid+w*y;
    for(long x=0;x<r;x++){ tmp[x]=b[0]; tmp[r+w+x]=b[w-1]; }
    memcpy(tmp+r,b,(size_t)w*sizeof(float));
    WSUM(out+w*y, tmp+r, tmp+i, tmp+2*r-i);
  }
}
