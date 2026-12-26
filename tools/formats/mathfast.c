/* The mod builder's small matrices, joint chains and animation curves (gmodel.py, battle_retarget.py,
   retarget_map.py) on Python's own objects; part of lz10_fast.c's library, used by mathfast.py.
   Every function gives the same bits as the Python function it stands for: the same operations in
   the same order, no fused multiply-add, sum() as this Python does it, the C runtime's sin / cos /
   asin / atan2 that Python's math uses. mathfast.py checks that when it loads them.

   No Python headers and no import library: mathfast.py hands over the addresses of the few
   functions of Python's C API (all in the stable ABI) and makes the functions callable. The
   layout of float, list and tuple is that of 64-bit CPython with the GIL (3.8 to 3.14). */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct { ptrdiff_t refs; void* type; } Obj;
typedef struct { Obj o; double v; } FloatObj;
typedef struct { Obj o; ptrdiff_t n; Obj** item; } ListObj;
typedef struct { Obj o; ptrdiff_t n; Obj* item[1]; } TupleObj;
typedef struct { const char* name; void* fn; int flags; const char* doc; } MethodDef;

static struct {
  Obj* (*float_new)(double);
  double (*as_double)(Obj*);
  Obj* (*list_new)(ptrdiff_t);
  void (*incref)(Obj*);
  void (*decref)(Obj*);
  Obj* (*err)(void);
  void (*err_set)(Obj*, const char*);
  Obj* (*dict_new)(void);
  Obj* (*dict_get)(Obj*, Obj*);
  int (*dict_set)(Obj*, Obj*, Obj*);
  int (*dict_next)(Obj*, ptrdiff_t*, Obj**, Obj**);
  long (*as_long)(Obj*);
  Obj* (*long_new)(long);
  Obj* (*tuple_new)(ptrdiff_t);
  int (*tuple_set)(Obj*, ptrdiff_t, Obj*);
  Obj* (*bytes_new)(const char*, ptrdiff_t);
  char* (*bytes_at)(Obj*);
  Obj* (*cfunction)(MethodDef*, Obj*, Obj*);
  double (*sin)(double);
  double (*cos)(double);
  double (*asin)(double);
  double (*atan2)(double, double);
} P;
static struct { Obj *Float, *List, *Tuple, *Long, *None, *TypeError; Obj *flags, *values, *channel, *keys, *konst, *node, *curves; } K;
static int g_comp;   /* sum() adds up the rounding errors (Python 3.12 and later) */

#define DEG (180.0 / 3.14159265358979323846)
#define RAD (3.14159265358979323846 / 180.0)
#define IS(o, T) (((Obj*)(o))->type == (void*)K.T)
#define ARGS Obj *self, Obj *const *a, ptrdiff_t n
#define NEED(k) do{ (void)self; if(n!=(k)){ P.err_set(K.TypeError,"mathfast: wrong number of arguments"); return 0; } }while(0)

static double num(Obj* o){ return IS(o,Float)?((FloatObj*)o)->v:P.as_double(o); }
/* -x as Python has it: the int 0 has no sign */
static double neg(Obj* o){ return IS(o,Float)?-((FloatObj*)o)->v:0.0-P.as_double(o); }
/* the items of a list or tuple of at least k */
static Obj** items(Obj* o, ptrdiff_t k){
  if(IS(o,List)&&((ListObj*)o)->n>=k) return ((ListObj*)o)->item;
  if(IS(o,Tuple)&&((TupleObj*)o)->n>=k) return ((TupleObj*)o)->item;
  P.err_set(K.TypeError,"mathfast: a list or tuple of numbers expected"); return 0; }
static double sum3(double x, double y, double z){
  double s=0.0+x;
  if(!g_comp){ s+=y; s+=z; return s; }
  double c=0.0, v[2]={y,z};
  for(int i=0;i<2;i++){ double t=s+v[i];
    if(fabs(s)>=fabs(v[i])) c+=(s-t)+v[i]; else c+=(v[i]-t)+s;
    s=t; }
  if(c&&isfinite(c)) s+=c;
  return s; }
/* rows x cols of a nested list; 0 with a Python error */
static int get(Obj* o, double* m, int cols){
  Obj** r=items(o,3); if(!r) return 0;
  for(int i=0;i<3;i++){ Obj** c=items(r[i],cols); if(!c) return 0;
    for(int j=0;j<cols;j++){ double v=num(c[j]); if(v==-1.0&&P.err()) return 0; m[i*cols+j]=v; } }
  return 1; }
static Obj* row(const double* v, int k){
  Obj* l=P.list_new(k); if(!l) return 0;
  for(int i=0;i<k;i++){ Obj* f=P.float_new(v[i]); if(!f){ P.decref(l); return 0; } ((ListObj*)l)->item[i]=f; }
  return l; }
static Obj* put(const double* m, int cols){
  Obj* l=P.list_new(3); if(!l) return 0;
  for(int i=0;i<3;i++){ Obj* r=row(m+i*cols,cols); if(!r){ P.decref(l); return 0; } ((ListObj*)l)->item[i]=r; }
  return l; }

/* ---- 3x3 (battle_retarget.py) */
static void mul3(const double* a, const double* b, double* o){
  for(int i=0;i<3;i++) for(int j=0;j<3;j++) o[3*i+j]=0.0+a[3*i]*b[j]+a[3*i+1]*b[3+j]+a[3*i+2]*b[6+j]; }
static void rot3(const double* m, int c, double* o){
  for(int j=0;j<3;j++){ double x=m[j], y=m[c+j], z=m[2*c+j], k=sqrt(sum3(x*x,y*y,z*z)); if(k==0.0) k=1.0;
    o[j]=x/k; o[3+j]=y/k; o[6+j]=z/k; } }
static Obj* f_mul(ARGS){ NEED(2); double x[9],y[9],o[9]; if(!get(a[0],x,3)||!get(a[1],y,3)) return 0; mul3(x,y,o); return put(o,3); }
static Obj* f_rot(ARGS){ NEED(1); double x[9],o[9]; if(!get(a[0],x,3)) return 0; rot3(x,3,o); return put(o,3); }
static Obj* f_tr(ARGS){ NEED(1);
  Obj **r=items(a[0],3), **c[3]; if(!r) return 0;
  for(int i=0;i<3;i++) if(!(c[i]=items(r[i],3))) return 0;
  Obj* l=P.list_new(3); if(!l) return 0;
  for(int i=0;i<3;i++){ Obj* w=P.list_new(3); if(!w){ P.decref(l); return 0; }
    for(int j=0;j<3;j++){ P.incref(c[j][i]); ((ListObj*)w)->item[j]=c[j][i]; }
    ((ListObj*)l)->item[i]=w; }
  return l; }
static Obj* f_pos(ARGS){ NEED(1);
  Obj** r=items(a[0],3); if(!r) return 0;
  Obj* l=P.list_new(3); if(!l) return 0;
  for(int i=0;i<3;i++){ Obj** c=items(r[i],4); if(!c){ P.decref(l); return 0; } P.incref(c[3]); ((ListObj*)l)->item[i]=c[3]; }
  return l; }
static Obj* f_euler_xyz(ARGS){ NEED(1); double m[9], e[3];
  if(!get(a[0],m,3)) return 0;
  Obj** r=items(a[0],3);
  double sy=neg(items(r[2],3)[0]);
  sy=sy<1.0?sy:1.0; sy=sy>-1.0?sy:-1.0;
  e[1]=P.asin(sy);
  if(fabs(sy)<0.99999){ e[0]=P.atan2(m[7],m[8]); e[2]=P.atan2(m[3],m[0]); }
  else { e[0]=P.atan2(neg(items(r[1],3)[2]),m[4]); e[2]=0.0; }
  for(int i=0;i<3;i++) e[i]=e[i]*DEG;
  return row(e,3); }
static Obj* f_axis_angle(ARGS){ NEED(2); Obj** k=items(a[0],3); if(!k) return 0;
  double x=num(k[0]), y=num(k[1]), z=num(k[2]), g=num(a[1]); if(P.err()) return 0;
  double c=P.cos(g), s=P.sin(g), t=1-c;
  double o[9]={t*x*x+c, t*x*y-s*z, t*x*z+s*y, t*x*y+s*z, t*y*y+c, t*y*z-s*x, t*x*z-s*y, t*y*z+s*x, t*z*z+c};
  return put(o,3); }

/* battle_retarget.Retarget.frame: the mapped joints' turns. locals_(pairs, matrices, order, rest):
   pairs [(joint, tr(rot(map rest)), correction, rot(battle rest))], matrices: the map joints' world
   matrices, order [(joint, parent)] parents first, rest [rot(local)] -> {joint: euler_xyz(local)} */
#define JOINTS 512
static void tmul(const double* p, const double* b, double* o){   /* mul(tr(p), b) */
  double t[9]={p[0],p[3],p[6],p[1],p[4],p[7],p[2],p[5],p[8]}; mul3(t,b,o); }
static void euler3(const double* m, double* e){
  double sy=-m[6];
  sy=sy<1.0?sy:1.0; sy=sy>-1.0?sy:-1.0;
  e[1]=P.asin(sy);
  if(fabs(sy)<0.99999){ e[0]=P.atan2(m[7],m[8]); e[2]=P.atan2(m[3],m[0]); }
  else { e[0]=P.atan2(-m[5],m[4]); e[2]=0.0; }
  for(int i=0;i<3;i++) e[i]=e[i]*DEG; }
static Obj* f_locals(ARGS){ NEED(4);
  static double bw[JOINTS][9], want[JOINTS][9]; static char has[JOINTS];
  if(!IS(a[0],List)||!IS(a[1],List)||!IS(a[2],List)||!IS(a[3],List)){ P.err_set(K.TypeError,"mathfast: lists expected"); return 0; }
  ListObj *ps=(ListObj*)a[0], *ms=(ListObj*)a[1], *od=(ListObj*)a[2], *re=(ListObj*)a[3];
  if(re->n>JOINTS||ms->n<ps->n){ P.err_set(K.TypeError,"mathfast: too many joints"); return 0; }
  memset(has,0,sizeof has);
  for(ptrdiff_t i=0;i<ps->n;i++){
    Obj** p=items(ps->item[i],4); double m[12], r[9], k[9], t[9]; if(!p||!get(ms->item[i],m,4)) return 0;
    long b=P.as_long(p[0]); if(b<0||b>=re->n){ P.err_set(K.TypeError,"mathfast: no such joint"); return 0; }
    rot3(m,4,r);
    if(!get(p[1],k,3)) return 0;
    mul3(r,k,t); if(!get(p[2],k,3)) return 0;
    mul3(t,k,r); if(!get(p[3],k,3)) return 0;
    mul3(r,k,want[b]); has[b]=1; }
  Obj* d=P.dict_new(); if(!d) return 0;
  static const double ONE[9]={1,0,0,0,1,0,0,0,1};
  for(ptrdiff_t q=0;q<od->n;q++){
    Obj** o=items(od->item[q],2); if(!o){ P.decref(d); return 0; }
    long i=P.as_long(o[0]), up=P.as_long(o[1]); const double* pr=up>=0?bw[up]:ONE;
    if(has[i]){ double l[9], e[3]; tmul(pr,want[i],l); euler3(l,e); memcpy(bw[i],want[i],sizeof bw[i]);
      Obj* v=row(e,3); if(!v){ P.decref(d); return 0; } P.dict_set(d,o[0],v); P.decref(v); }
    else { double r[9]; if(!get(((ListObj*)re)->item[i],r,3)){ P.decref(d); return 0; } mul3(pr,r,bw[i]); } }
  if(P.err()){ P.decref(d); return 0; }
  return d; }
/* retarget_map._cloth: the largest angle a chain needs to clear the points.
   clear(need, legs, thick, others, their thick, p, h, k, near, far, side, wide) */
static Obj* f_clear(ARGS){ NEED(12);
  double need=num(a[0]), p[3], h[3], k[3], near_=num(a[8]), far_=num(a[9]), side=num(a[10]), wide=num(a[11]);
  Obj** v[3]={items(a[5],3),items(a[6],3),items(a[7],3)}; if(!v[0]||!v[1]||!v[2]) return 0;
  for(int i=0;i<3;i++){ p[i]=num(v[0][i]); h[i]=num(v[1][i]); k[i]=num(v[2][i]); }
  for(int s=0;s<2;s++){ ListObj* l=(ListObj*)a[1+2*s]; double th=num(a[2+2*s]);
    if((Obj*)l==K.None) continue;
    if(!IS(l,List)){ P.err_set(K.TypeError,"mathfast: a list expected"); return 0; }
    for(ptrdiff_t i=0;i<l->n;i++){ Obj** q=items(l->item[i],3); if(!q) return 0;
      double x=num(q[0])+th*h[0]-p[0], y=num(q[1])+th*h[1]-p[1], z=num(q[2])+th*h[2]-p[2];
      if(-y<near_||x*x+y*y+z*z>far_) continue;
      if(fabs(x*k[0]+y*k[1]+z*k[2]-side)>wide) continue;
      double d[3]={p[0]+x-p[0],p[1]+y-p[1],p[2]+z-p[2]};
      double g=P.atan2(sum3(d[0]*h[0],d[1]*h[1],d[2]*h[2]),sum3(d[0]*0.0,d[1]*-1.0,d[2]*0.0))*DEG;
      if(g>need) need=g; } }
  if(P.err()) return 0;
  return P.float_new(need); }
/* tint_tpl's pixels: tint(rgba, width, height, r, g, b, gain) -> RGBA8 tiles */
static Obj* f_tint(ARGS){ NEED(7);
  const unsigned char* px=(const unsigned char*)P.bytes_at(a[0]); long w=P.as_long(a[1]), h=P.as_long(a[2]); double c[3]={num(a[3]),num(a[4]),num(a[5])}, gain=num(a[6]);
  if(P.err()) return 0;
  long tw=(w+3)/4, th=(h+3)/4;
  Obj* r=P.bytes_new(0,(ptrdiff_t)tw*th*64); if(!r) return 0;
  unsigned char* o=(unsigned char*)P.bytes_at(r); memset(o,0,(size_t)(tw*th*64));
  for(long y=0;y<h;y++) for(long x=0;x<w;x++){ const unsigned char* s=px+4*(y*w+x);
    double L=(0.299*s[0]+0.587*s[1]+0.114*s[2])/255.0*gain; unsigned char v[3];
    for(int i=0;i<3;i++){ double q=L*c[i]; v[i]=q>=255?255:(unsigned char)q; }
    unsigned char* t=o+64*((y/4)*tw+x/4)+2*((y%4)*4+x%4);
    t[0]=s[3]; t[1]=v[0]; t[32]=v[1]; t[33]=v[2]; }
  return r; }

/* ---- 3x4 (gmodel.py) */
static void mul4(const double* a, const double* b, double* o){
  for(int i=0;i<3;i++){ const double* r=a+4*i;
    for(int j=0;j<3;j++) o[4*i+j]=r[0]*b[j]+r[1]*b[4+j]+r[2]*b[8+j];
    o[4*i+3]=r[0]*b[3]+r[1]*b[7]+r[2]*b[11]+r[3]; } }
static const double ID[12]={1,0,0,0, 0,1,0,0, 0,0,1,0};
static void euler(double rx, double ry, double rz, long order, double* o){
  if(order==1&&rx!=0.0&&ry!=0.0&&rz!=0.0){
    double x=rx*RAD, y=ry*RAD, z=rz*RAD;
    double cx=P.cos(x), sx=P.sin(x), cy=P.cos(y), sy=P.sin(y), cz=P.cos(z), sz=P.sin(z), p=sy*sx, q=sy*cx;
    double m[12]={cz*cy, cz*p-sz*cx, cz*q+sz*sx, 0.0, sz*cy, sz*p+cz*cx, sz*q-cz*sx, 0.0, -sy, cy*sx, cy*cx, 0.0};
    memcpy(o,m,sizeof m); return; }
  static const char* ORD[]={"xyz","xyz","yzx","zxy","xzy","yxz","zyx","xyz","yzx","zxy","xzy","yxz","zyx"};
  const char* s=ORD[order>=1&&order<=12?order:0];
  memcpy(o,ID,sizeof ID);
  for(int i=0;i<3;i++){
    double v=s[i]=='x'?rx:s[i]=='y'?ry:rz, t[12];
    if(v==0.0) continue;
    double c=P.cos(v*RAD), k=P.sin(v*RAD);
    double X[12]={1,0,0,0, 0,c,-k,0, 0,k,c,0}, Y[12]={c,0,k,0, 0,1,0,0, -k,0,c,0}, Z[12]={c,-k,0,0, k,c,0,0, 0,0,1,0};
    mul4(s[i]=='x'?X:s[i]=='y'?Y:Z,o,t); memcpy(o,t,sizeof t); } }
static void before(double x, double y, double z, double* m){   /* mat_trans * m */
  double t[12]={1,0,0,x, 0,1,0,y, 0,0,1,z}, o[12]; mul4(t,m,o); memcpy(m,o,sizeof o); }
static void after(double* m, const double* b){ double o[12]; mul4(m,b,o); memcpy(m,o,sizeof o); }
static void after_t(double x, double y, double z, double* m){ double t[12]={1,0,0,x, 0,1,0,y, 0,0,1,z}; after(m,t); }
/* GNode.local_matrix */
static void local(const double* v, unsigned long f, long order, double* m){
  double t[12];
  memcpy(m,ID,sizeof ID);
  if(f&0x10){
    euler(v[3],v[4],v[5],order,m);
    if(f&0x40){ euler(v[9],v[10],v[11],order,t); double o[12]; mul4(t,m,o); memcpy(m,o,sizeof o); }
    if(f&0x800){ euler(v[24],v[25],v[26],order,t); after(m,t); }
    if(f&0x80){ after_t(-v[12],-v[13],-v[14],m); before(v[12],v[13],v[14],m);
      if(f&0x200) before(v[18],v[19],v[20],m); } }
  if(f&0x8){
    double s[12]={v[0],0,0,0, 0,v[1],0,0, 0,0,v[2],0};
    if(f&0x100){ after_t(-v[15],-v[16],-v[17],s); before(v[15],v[16],v[17],s);
      if(f&0x400) before(v[21],v[22],v[23],s); }
    after(m,s); }
  if(f&0x20){ m[3]+=v[6]; m[7]+=v[7]; m[11]+=v[8]; } }
static Obj* f_mat_mul(ARGS){ NEED(2); double x[12],y[12],o[12]; if(!get(a[0],x,4)||!get(a[1],y,4)) return 0; mul4(x,y,o); return put(o,4); }
static Obj* f_mat_euler(ARGS){ if(n!=3&&n!=4) NEED(4);
  double x=num(a[0]), y=num(a[1]), z=num(a[2]), o[12]; long k=n==4?P.as_long(a[3]):1; if(P.err()) return 0;
  euler(x,y,z,k,o); return put(o,4); }

/* gmodel.World: one record per joint of the scene, in a bytearray's memory that mathfast.py owns */
typedef struct { double rest[27], val[27], loc[12]; long parent, order; unsigned long flags, used; long have; } Joint;
static Obj* f_joint_size(ARGS){ NEED(0); (void)a; return P.long_new((long)sizeof(Joint)); }
/* joint(address, index, parent, flags, order, values) */
static Obj* f_joint(ARGS){ NEED(6);
  Joint* j=(Joint*)(uintptr_t)num(a[0])+P.as_long(a[1]); Obj** v=items(a[5],27); if(!v) return 0;
  j->parent=P.as_long(a[2]); j->flags=(unsigned long)num(a[3]); j->order=P.as_long(a[4]); j->have=0;
  for(int i=0;i<27;i++) j->rest[i]=num(v[i]);
  if(P.err()) return 0;
  P.incref(K.None); return K.None; }
/* a world matrix (new or kept) into out, with its parents' */
static Obj* world(Joint* js, Obj** out, Obj** ups, Obj** ms, Obj* pose, long i, Obj* ident, Obj** ix, int deep){
  if(out[i]!=K.None) return out[i];
  Joint* j=js+i; Obj* up=ident;
  if(deep>4000){ P.err_set(K.TypeError,"mathfast: joints in a circle"); return 0; }
  if(j->parent>=0&&!(up=world(js,out,ups,ms,pose,j->parent,ident,ix,deep+1))) return 0;
  double val[27]; unsigned long f=j->flags;
  memcpy(val,j->rest,sizeof val);
  Obj* p=P.dict_get(pose,ix[i]);
  if(p){
    Obj *fl=P.dict_get(p,K.flags), *vs=P.dict_get(p,K.values), *ch, *v; ptrdiff_t at=0;
    if(!fl||!vs){ P.err_set(K.TypeError,"mathfast: a pose without flags or values"); return 0; }
    f|=(unsigned long)num(fl);
    while(P.dict_next(vs,&at,&ch,&v)){ long c=P.as_long(ch); double d=num(v); if(c>=0&&c<27) val[c]=d; }
    if(P.err()) return 0; }
  int same=j->have&&j->used==f&&!memcmp(val,j->val,sizeof val);
  if(!same){ local(val,f,j->order,j->loc); memcpy(j->val,val,sizeof val); j->used=f; j->have=1; }
  if(!same||ups[i]!=up){
    double u[12], o[12]; if(!get(up,u,4)) return 0;
    mul4(u,j->loc,o);
    Obj *m=put(o,4), *old; if(!m) return 0;
    old=ms[i]; ms[i]=m; P.decref(old);
    P.incref(up); old=ups[i]; ups[i]=up; P.decref(old); }
  P.incref(ms[i]); P.decref(out[i]); out[i]=ms[i];
  return out[i]; }
/* world(address, out, ups, ms, pose, index, identity, indices) */
static Obj* f_world(ARGS){ NEED(8);
  long i=P.as_long(a[5]), k=(long)((ListObj*)a[1])->n;
  if(i<0) i+=k;
  if(i<0||i>=k){ P.err_set(K.TypeError,"mathfast: no such joint"); return 0; }
  Obj* m=world((Joint*)(uintptr_t)num(a[0]),((ListObj*)a[1])->item,((ListObj*)a[2])->item,((ListObj*)a[3])->item,a[4],i,a[6],((TupleObj*)a[7])->item,0);
  if(m) P.incref(m);
  return m; }
/* the origins of joints: places(the arguments of world without the index, [(joint, other joint or
   None)]) -> [origin, and with another joint the middle between the two, ...] */
static Obj* f_places(ARGS){ NEED(8);
  Joint* js=(Joint*)(uintptr_t)num(a[0]); Obj **out=((ListObj*)a[1])->item, **ups=((ListObj*)a[2])->item, **ms=((ListObj*)a[3])->item, **ix=((TupleObj*)a[6])->item;
  ListObj* ps=(ListObj*)a[7]; long k=(long)((ListObj*)a[1])->n; ptrdiff_t cnt=0, at=0;
  if(!IS(ps,List)){ P.err_set(K.TypeError,"mathfast: a list expected"); return 0; }
  for(ptrdiff_t i=0;i<ps->n;i++){ Obj** p=items(ps->item[i],2); if(!p) return 0; cnt+=p[1]==K.None?1:2; }
  Obj* l=P.list_new(cnt); if(!l) return 0;
  for(ptrdiff_t i=0;i<ps->n;i++){ Obj** p=items(ps->item[i],2); double o[2][3], v[3];
    for(int j=0;j<(p[1]==K.None?1:2);j++){ long q=P.as_long(p[j]); Obj *m, **r;
      if(q<0||q>=k){ P.err_set(K.TypeError,"mathfast: no such joint"); goto no; }
      if(!(m=world(js,out,ups,ms,a[4],q,a[5],ix,0))||!(r=items(m,3))) goto no;
      for(int c=0;c<3;c++){ Obj** e=items(r[c],4); if(!e) goto no; o[j][c]=num(e[3]); } }
    if(P.err()||!(((ListObj*)l)->item[at++]=row(o[0],3))) goto no;
    if(p[1]!=K.None){ for(int c=0;c<3;c++) v[c]=(o[0][c]+o[1][c])/2; if(!(((ListObj*)l)->item[at++]=row(v,3))) goto no; } }
  return l;
no: P.decref(l); return 0; }
/* battle_retarget.MapWorld: pivot(m, values) moves the origin to the rotate pivot */
static Obj* f_pivot(ARGS){ NEED(2); double m[12]; Obj** v=items(a[1],15); if(!v||!get(a[0],m,4)) return 0;
  double x=num(v[12]), y=num(v[13]), z=num(v[14]);
  for(int i=0;i<3;i++){ double* r=m+4*i; r[3]=sum3(r[0]*x,r[1]*y,r[2]*z)+r[3]; }
  return put(m,4); }

/* ---- animations. GAnim.sample(tracks, frame) */
static Obj* f_sample(ARGS){ NEED(2);
  double fr=num(a[1]); Obj* pose=P.dict_new(); if(!pose) return 0;
  ptrdiff_t nt=((ListObj*)a[0])->n;
  for(ptrdiff_t t=0;t<nt;t++){
    Obj *tr=((ListObj*)a[0])->item[t], *cs=P.dict_get(tr,K.curves), *vals=P.dict_new(), *e=P.dict_new();
    for(ptrdiff_t c=0;c<((ListObj*)cs)->n;c++){
      Obj *cu=((ListObj*)cs)->item[c], *ch=P.dict_get(cu,K.channel), *ks=P.dict_get(cu,K.keys), *v; int own=0;
      ptrdiff_t nk=((ListObj*)ks)->n; Obj** k=((ListObj*)ks)->item;
      #define KEY(i, w) (((TupleObj*)k[i])->item[w])
      if(!nk){ v=P.dict_get(cu,K.konst); if(!v){ v=P.float_new(0.0); own=1; } }
      else if(fr<=num(KEY(0,0))) v=KEY(0,1);
      else if(fr>=num(KEY(nk-1,0))) v=KEY(nk-1,1);
      else {
        ptrdiff_t lo=1, hi=nk-1;
        while(lo<hi){ ptrdiff_t mid=(lo+hi)/2; if(num(KEY(mid,0))<fr) lo=mid+1; else hi=mid; }
        double a0=num(KEY(lo-1,0)), b0=num(KEY(lo,0)), a1=num(KEY(lo-1,1)), b1=num(KEY(lo,1));
        double s=b0!=a0?(fr-a0)/(b0-a0):0.0;
        v=P.float_new(a1+(b1-a1)*s); own=1; }
      #undef KEY
      P.dict_set(vals,ch,v); if(own) P.decref(v); }
    P.dict_set(e,K.flags,P.dict_get(tr,K.flags)); P.dict_set(e,K.values,vals); P.decref(vals);
    P.dict_set(pose,P.dict_get(tr,K.node),e); P.decref(e); }
  if(P.err()){ P.decref(pose); return 0; }
  return pose; }
/* s16 keys (GAnim._curve): keys(data, offset, count, divisor) -> [(frame, value)] */
static Obj* f_keys(ARGS){ NEED(4);
  const unsigned char* d=(const unsigned char*)P.bytes_at(a[0]); long at=P.as_long(a[1]), k=P.as_long(a[2]); double q=num(a[3]);
  if(P.err()) return 0;
  Obj* l=P.list_new(k); if(!l) return 0;
  for(long i=0;i<k;i++){ const unsigned char* b=d+at+4*i;
    Obj* t=P.tuple_new(2); if(!t){ P.decref(l); return 0; }
    P.tuple_set(t,0,P.long_new((int16_t)(b[0]<<8|b[1]))); P.tuple_set(t,1,P.float_new((int16_t)(b[2]<<8|b[3])/q));
    ((ListObj*)l)->item[i]=t; }
  return l; }
/* battle_retarget.unwrap */
static Obj* f_unwrap(ARGS){ NEED(1); ptrdiff_t k=IS(a[0],List)?((ListObj*)a[0])->n:-1;
  if(k<0){ P.err_set(K.TypeError,"mathfast: a list expected"); return 0; }
  Obj* l=P.list_new(k); if(!l) return 0;
  double prev=0;
  for(ptrdiff_t i=0;i<k;i++){ Obj* o=((ListObj*)a[0])->item[i]; double v=num(o), w=v;
    if(i){ while(v-prev>180) v-=360; while(v-prev<-180) v+=360; }
    if(v==w){ P.incref(o); } else if(!(o=P.float_new(v))){ P.decref(l); return 0; }
    ((ListObj*)l)->item[i]=o; prev=v; }
  if(P.err()){ P.decref(l); return 0; }
  return l; }
/* write_ga: one channel's keys. curve(values, frames, scratch bytearray's address) ->
   (shift, last frame, count, bytes); None: a key does not fit, Python says so */
static Obj* f_curve(ARGS){ NEED(3);
  if(!IS(a[0],List)||!IS(a[1],List)){ P.err_set(K.TypeError,"mathfast: lists expected"); return 0; }
  ptrdiff_t k=((ListObj*)a[0])->n, kf=((ListObj*)a[1])->n; Obj **v=((ListObj*)a[0])->item, **f=((ListObj*)a[1])->item;
  unsigned char* out=(unsigned char*)(uintptr_t)num(a[2]);
  double mx=0; int shift=0; long cnt=0, r1=0, r2=0, last=0;
  for(ptrdiff_t i=0;i<k;i++){ double x=fabs(num(v[i])); if(!(x<1e30)) goto no; if(x>mx) mx=x; }
  if(mx==0) mx=1.0;
  while(shift<15&&mx*(double)(1<<(shift+1))<32000) shift++;
  if(k>kf) k=kf;
  for(ptrdiff_t i=0;i<k;i++){
    double x=rint(num(v[i])*(double)(1<<shift)); long fr=P.as_long(f[i]);
    if(x<-32768||x>32767||fr<-32768||fr>32767) goto no;
    long r=(long)x;
    if(cnt>=2&&r1==r&&r2==r) cnt--; else { r2=r1; r1=r; }
    unsigned char* o=out+4*cnt++; o[0]=(unsigned char)(fr>>8); o[1]=(unsigned char)fr; o[2]=(unsigned char)(r>>8); o[3]=(unsigned char)r; last=fr; }
  if(P.err()) return 0;
  { Obj* t=P.tuple_new(4); if(!t) return 0;
    P.tuple_set(t,0,P.long_new(shift)); P.tuple_set(t,1,P.long_new(last)); P.tuple_set(t,2,P.long_new(cnt));
    P.tuple_set(t,3,P.bytes_new((char*)out,4*cnt)); return t; }
no:
  if(P.err()) return 0;
  P.incref(K.None); return K.None; }

#define F(x) {#x, (void*)f_##x, 0x80, 0}   /* METH_FASTCALL */
static MethodDef DEFS[]={F(mul),F(rot),F(tr),F(pos),F(euler_xyz),F(axis_angle),F(locals),F(clear),F(tint),F(mat_mul),F(mat_euler),F(joint_size),F(joint),
  F(world),F(places),F(pivot),F(sample),F(keys),F(unwrap),F(curve)};
#undef F
/* api: the addresses in P's order; konst: the objects in K's order. A dict {name: function} */
Obj* fe9_math(void** api, Obj** konst, int comp){
  memcpy(&P,api,sizeof P); memcpy(&K,konst,sizeof K); g_comp=comp;
  Obj* d=P.dict_new(); if(!d) return 0;
  for(size_t i=0;i<sizeof DEFS/sizeof *DEFS;i++){
    Obj* f=P.cfunction(DEFS+i,0,0); if(!f) return 0;
    Obj* nm=P.bytes_new(DEFS[i].name,(ptrdiff_t)strlen(DEFS[i].name)); P.dict_set(d,nm,f); P.decref(nm); P.decref(f); }
  return d; }
