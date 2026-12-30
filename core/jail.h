// 탈옥 연구소: 감옥의 규칙. 한 틱 = 1초.
// 여기에는 물건의 성질과 몸이 할 수 있는 일만 있습니다. "이렇게 탈옥해라"는 없습니다.
#pragma once
#include "base.h"
#define W 28
#define H 18
#define N (W*H)
#define MO 64            // 물건 최대
#define MB 9             // 죄수 3 + 간수 4 + 개 2
#define NPR 3
#define FG 3             // 간수 첫 번호
#define NGU 4
#define FD 7             // 개 첫 번호
#define NDG 2
#define MC 110           // 한 번에 고를 수 있는 일 최대
#define INF 9999

enum { OUT, WALL, BRICKW, BARS, FENCEW, FLOOR, STAFF, YARD, HOLE };                      // 바닥
enum { K_NONE, K_KEY, K_SPOON, K_UNIFORM, K_SHEET, K_COOKIE, K_RADIO, K_SOAP, K_CRATE,  // 들 수 있는 것
       K_CART, K_BIN, K_VENT, K_CAM, K_FUSE, K_ALARM, K_BED, K_DOOR, K_LOCK, K_EDOOR, K_BRICK, K_FENCE, NK };
#define P_CARRY 1
#define P_BULKY 2     // 두 손으로 들고, 길과 눈을 막고, 밟고 올라설 수 있음
#define P_HIDE 4      // 안에 숨을 수 있음
#define P_SOFT 8      // 덮고, 이불 속 사람인 척할 수 있음
#define P_CONTRA 16   // 들키면 빼앗김
#define P_FIXED 32
#define P_STEP 64     // 밟고 올라설 수 있음
#define P_DOOR 128
static const int PROP[NK]={0, P_CARRY|P_CONTRA, P_CARRY|P_CONTRA, P_CARRY|P_CONTRA|P_SOFT, P_CARRY|P_SOFT, P_CARRY, P_CARRY, P_CARRY,
  P_CARRY|P_BULKY|P_STEP|P_SOFT, P_CARRY|P_BULKY|P_STEP|P_HIDE, P_BULKY|P_STEP|P_HIDE|P_FIXED, P_FIXED, P_FIXED, P_FIXED, P_FIXED, P_FIXED|P_STEP,
  P_FIXED|P_DOOR, P_FIXED|P_DOOR, P_FIXED|P_DOOR, P_FIXED, P_FIXED};

// 죄수가 하는 일, 간수가 하는 일
enum { V_WAIT, V_WAITL, V_LEAVE, V_WEAR, V_OUT, V_GOTO, V_TAKE, V_ENTER, V_PRESS, V_CLIMB, V_DIG, V_COVER, V_GIVE, V_PLACE, V_CRAWL,
       V_STAND, V_INSPECT, V_CHECK, V_NOISE, NV };
// 소리의 종류
enum { Z_NONE, Z_DIG, Z_RADIO, Z_ALARM, Z_BARK, Z_CAM, Z_THUD, NZ };
// 기록되는 사건
enum { E_NONE, E_TAKE, E_STEAL, E_ENTER, E_LEAVE, E_CRAWL, E_WEAR, E_DUG, E_UNSCREW, E_COVER, E_DUMMY, E_GIVE, E_PLACE, E_ALARM, E_FUSE, E_CLIMB,
       E_TAIL, E_KEYDOOR, E_EDOOR, E_ALARMDOOR, E_CATCH, E_ESCAPE, E_NOTICE, E_LOST, E_EAT, E_LICK, E_SLIP, E_LURED, E_INSPECT, E_FOUND, E_REPAIR,
       E_LIGHTS, E_MISSING, E_ROLL, E_FOOLED, E_FRISK, E_CARTGO, E_CARTBACK, E_STOP, E_WANTED, E_HOLE, E_PUSH, E_DECIDE, NE };
// 빠져나간 길과 쓴 꾀 (작전 이름표)
enum { M_HOLE=1, M_FENCE=2, M_VENT=4, M_KEY=8, M_UNIFORM=16, M_TAIL=32, M_ALARM=64, M_CART=128, M_PUSHED=256, M_FUSE=512, M_COOKIE=1024, M_RADIO=2048,
       M_COVER=4096, M_DUMMY=8192, M_SOAP=16384, M_BUDDY=32768, M_WEDGE=65536, M_WALK=131072 };

// 마지막에 바깥으로 나간 문
enum { G_WALK, G_HOLE, G_FENCE, G_KEY, G_UNI, G_TAIL, G_ALARM, G_WEDGE, G_CART, G_PUSHED };

typedef struct { u8 k, st, known, param; i16 at, home, hp; i8 by, wasby; u8 occ; } Obj; // by: 들고 있는 몸, occ: 안에 있는 죄수 비트
typedef struct {
  u32 rng; i16 at, home, prev; i8 hold[2], worn, in; u8 on, dir, free, stun, caught, wanted, slow;
  u8 verb, phase; i16 tgt; i8 item; i16 timer, age; i16 plen, ppos; u8 path[96];
  u8 busy;                       // 0이면 새로 정해야 함
  u8 illegal, idle;              // 지금 하는 짓이 수상한가
  i8 chase; u8 lost; i16 last;   // 간수: 쫓는 죄수
  u8 note[NPR];                  // 간수: 죄수별 의심
  i16 nz; u8 nk, nage;           // 들은 소리
  u8 lostkey, keyid;               // 간수: 열쇠가 없어진 걸 알아챌 때까지
  u8 friendly;                   // 개: 정든 죄수 비트
  int mask; u8 gate; u8 vent;             // 죄수: 쓴 꾀, 환풍구 안
  int start;
} Body;
typedef struct {
  u32 rng; i16 t, T; u8 terr[N]; u8 dmap[N], bmap[N]; Obj o[MO]; int no; Body b[MB];
  u8 stopat; u8 dark; i16 darkt, fire; i16 cart_o; i8 cartst; i16 cartt, cartstuck; int cartpos; int rolls; u8 over; int nesc; u8 rec; i16 cartper, cart0;
} World;
typedef struct { u8 verb; i16 tgt; i8 item; i16 stand; i16 dist; i16 aux; } Cand;
typedef struct { i16 t; u8 e; i8 who; i16 a, b, c; } Ev;
#define MAXEV 4096
static Ev EV[MAXEV]; static int NEV;
static i16 VSEG[MO][8]; static int VSEGN[MO];     // 울타리 토막의 칸들
static u8 ROOM[N]; static int NROOM;              // 방 번호(벽과 문으로 나뉨)
static u8 SEENBY[N];
static i16 CARTPATH[256]; static int CARTN;
static int REWARD_P[NPR]; static int REWARD_ESC;

static inline int rnd(World*w,int n){ u32 x=w->rng; x^=x<<13; x^=x>>17; x^=x<<5; w->rng=x; return (int)((x>>8)%(u32)n); }
static inline int rndb(Body*b,int n){ u32 x=b->rng; x^=x<<13; x^=x>>17; x^=x<<5; b->rng=x; return (int)((x>>8)%(u32)n); } // 몸마다 따로 굴리는 주사위
static inline void ev(World*w,int e,int who,int a,int b,int c){ if(NEV<MAXEV){ Ev*x=&EV[NEV++]; x->t=w->t;x->e=e;x->who=who;x->a=a;x->b=b;x->c=c; } }
static const int DX[4]={1,-1,W,-W};
static inline int tx(int i){return i%W;} static inline int ty(int i){return i/W;}
static inline int iabs(int a){return a<0?-a:a;}
static inline int cheb(int a,int b){int x=iabs(tx(a)-tx(b)),y=iabs(ty(a)-ty(b));return x>y?x:y;}
static inline int manh(int a,int b){return iabs(tx(a)-tx(b))+iabs(ty(a)-ty(b));}
static inline int nb(int i,int d){ if(d==0&&tx(i)==W-1)return -1; if(d==1&&tx(i)==0)return -1; if(d==2&&i>=N-W)return -1; if(d==3&&i<W)return -1; return i+DX[d]; }
static inline int isfloor(int t){return t==OUT||t>=FLOOR;}
static inline int seethru(int t){return t!=WALL&&t!=BRICKW;}
#define ISP(b) ((b)<NPR)
#define ISG(b) ((b)>=FG&&(b)<FD)
#define ISD(b) ((b)>=FD&&(b)<MB)

static inline int disguised(World*w,int p){ int u=w->b[p].worn; return u>=0&&!w->o[u].known; }
static inline int haskey(World*w,Body*b){ for(int h=0;h<2;h++) if(b->hold[h]>=0){ Obj*o=&w->o[b->hold[h]]; if(o->k==K_KEY&&!o->known) return 1; } return 0; }
static int wedged(World*w,int t){ for(int i=0;i<w->no;i++){Obj*o=&w->o[i]; if((PROP[o->k]&P_CARRY)&&o->by<0&&o->at==t&&!(PROP[o->k]&P_BULKY)) return 1;} return 0; }
// 이 몸이 이 칸에 설 수 있나
static inline int pass(World*w,int b,int t){
  if(!isfloor(w->terr[t])) return 0;
  if(w->bmap[t]) return 0;
  int d=w->dmap[t];
  if(d){ Obj*o=&w->o[d-1]; if(o->st) return 1; if(o->k==K_DOOR) return !ISD(b); if(ISG(b)) return o->k==K_LOCK||!w->dark;
    if(ISD(b)) return 0; if(b==99) return 1; if(b>=100) return 0;
    if(o->k==K_LOCK) return haskey(w,&w->b[b]);
    return disguised(w,b)&&!w->dark; }
  if(w->terr[t]==OUT&&b!=99&&!ISP(b)) return 0;
  return 1;
}
static i16 DIST[N], Q[N]; static u8 FROM[N];
static void flood(World*w,int b,int s){
  for(int i=0;i<N;i++) DIST[i]=INF; int h=0,e=0; Q[e++]=s; DIST[s]=0; FROM[s]=4;
  while(h<e){ int c=Q[h++]; if(w->terr[c]==OUT&&c!=s&&b!=99) continue;
    for(int d=0;d<4;d++){ int n=nb(c,d); if(n<0||DIST[n]!=INF||!pass(w,b,n)) continue; DIST[n]=DIST[c]+1; FROM[n]=d; Q[e++]=n; } }
}
static int setpath(Body*b,int s,int g){ if(DIST[g]>=INF) return 0; int n=DIST[g]; if(n>95){ while(n>95){ g-=DX[FROM[g]]; n--; } }
  b->plen=n; b->ppos=0; int c=g; for(int i=n-1;i>=0;i--){ b->path[i]=FROM[c]; c-=DX[FROM[c]]; } return 1; }
// 팔이 닿는 자리: 그 칸, 옆 칸, 철창 하나 너머
static int reach(World*w,int t){ int best=-1,bd=INF; if(DIST[t]<bd){bd=DIST[t];best=t;}
  for(int d=0;d<4;d++){ int n=nb(t,d); if(n<0) continue; if(DIST[n]<bd){bd=DIST[n];best=n;} 
    if(w->terr[n]==BARS||w->terr[n]==FENCEW){ int m=nb(n,d); if(m>=0&&DIST[m]<bd){bd=DIST[m];best=m;} } } return best; }
static int los(World*w,int a,int b);
// 던져 줄 수 있는 자리: 다섯 칸 안이고 사이가 트인 곳(철창 너머도 됨)
static int throwspot(World*w,int t){ int best=-1,bd=INF; for(int y=ty(t)-4;y<=ty(t)+4;y++) for(int x=tx(t)-4;x<=tx(t)+4;x++){ if(x<0||y<0||x>=W||y>=H) continue; int c=y*W+x; if(DIST[c]<bd&&w->terr[c]!=OUT&&(c==t||los(w,c,t))){ bd=DIST[c]; best=c; } } return best; }
static int canthrow(World*w,int s,int t){ return s==t||(cheb(s,t)<=5&&los(w,s,t)); }
static int canreach(World*w,int s,int t){ if(s==t) return 1; for(int d=0;d<4;d++){ int n=nb(t,d); if(n<0) continue; if(n==s) return 1; if(w->terr[n]==BARS||w->terr[n]==FENCEW){ if(nb(n,d)==s) return 1; } } return 0; }
static int los(World*w,int a,int b){
  int x0=tx(a),y0=ty(a),x1=tx(b),y1=ty(b),dx=iabs(x1-x0),dy=iabs(y1-y0),sx=x0<x1?1:-1,sy=y0<y1?1:-1,e=dx-dy;
  while(1){ int e2=2*e; if(e2>-dy){e-=dy;x0+=sx;} if(e2<dx){e+=dx;y0+=sy;} int c=y0*W+x0; if(c==b) return 1;
    if(!seethru(w->terr[c])) return 0; if(w->bmap[c]) return 0; int d=w->dmap[c]; if(d&&!w->o[d-1].st) return 0; } }
// d 방향을 보는 눈에 b가 드는가 (앞쪽 90도, 바로 옆은 항상)
static int incone(int a,int b,int dir,int range){ int dx=tx(b)-tx(a),dy=ty(b)-ty(a); if(a==b) return 1;
  if(dx*dx+dy*dy>range*range) return 0; if(iabs(dx)<=1&&iabs(dy)<=1&&range>=2){ int f=dir==0?dx:dir==1?-dx:dir==2?dy:-dy; return f>=0; }
  int f=dir==0?dx:dir==1?-dx:dir==2?dy:-dy, s=dir<2?iabs(dy):iabs(dx); return f>0&&s<=f; }
static int gsees(World*w,int g,int t){ Body*b=&w->b[g]; if(b->stun) return 0; return incone(b->at,t,b->dir,w->dark?2:8)&&(b->at==t||los(w,b->at,t)); }
static inline int camdir(World*w,Obj*o){ int p=o->param&3, ph=(w->t/12)&3; static const u8 L[4]={3,2,0,1}, R[4]={2,3,1,0}; return ph==1?L[p]:ph==3?R[p]:p; }
static int csees(World*w,Obj*o,int t){ return !w->dark&&!o->st&&incone(o->at,t,camdir(w,o),7)&&los(w,o->at,t); }

static void emit(World*w,int at,int r,int z,int by){
  for(int g=FG;g<FD;g++){ Body*b=&w->b[g]; if(!b->on) continue; if(r<90&&cheb(b->at,at)>r) continue;
    if(b->nk!=z||b->nage>12||manh(b->nz,at)>4){ if(b->chase<0&&b->verb!=V_CHECK) b->busy=0; }
    b->nz=at; b->nk=z; b->nage=0; } }
static void bmapset(World*w,int i,int on){ Obj*o=&w->o[i]; if(PROP[o->k]&P_BULKY) w->bmap[o->at]=on?i+1:0; }
static void letgo(World*w,Body*b,int h,int at){ int i=b->hold[h]; if(i<0) return; Obj*o=&w->o[i]; o->by=-1; o->at=at; if(PROP[o->k]&P_BULKY){ b->hold[0]=b->hold[1]=-1; bmapset(w,i,1);} else b->hold[h]=-1; }
static void sendhome(World*w,int i){ Obj*o=&w->o[i]; if(PROP[o->k]&P_BULKY) return; if(o->home<0&&o->param&&w->b[FG+o->param-1].on&&w->b[FG+o->param-1].hold[0]<0){ o->by=FG+o->param-1; o->at=w->b[o->by].at; o->known=0; o->st=0; w->b[o->by].hold[0]=i; w->b[o->by].lostkey=0; return; } o->by=-1; if(o->home<0){ return; } o->at=o->home; o->st=0; o->known=0; }
static int heldbulky(World*w,Body*b){ return b->hold[0]>=0&&(PROP[w->o[b->hold[0]].k]&P_BULKY); }
static void unhide(World*w,int p){ Body*b=&w->b[p]; if(b->in>=0){ w->o[b->in].occ&=~(1<<p); b->in=-1; } b->vent=0; }
static int freespot(World*w,int b,int t){ if(pass(w,b,t)&&!w->dmap[t]) return t; for(int d=0;d<4;d++){int n=nb(t,d); if(n>=0&&pass(w,b,n)&&!w->dmap[n]) return n;} return -1; }

static void capture(World*w,int g,int p){
  Body*b=&w->b[p]; if(!b->on||b->free) return; unhide(w,p);
  ev(w,E_CATCH,g,p,b->at,b->illegal);
  for(int h=0;h<2;h++) if(b->hold[h]>=0){ int i=b->hold[h]; if(PROP[w->o[i].k]&P_CONTRA){ b->hold[h]=-1; sendhome(w,i);} else { int s=freespot(w,100,b->at); if(s<0||!(PROP[w->o[i].k]&P_BULKY)) s=b->at; letgo(w,b,h,s);} if(b->hold[0]<0&&b->hold[1]==-2) b->hold[1]=-1; }
  if(b->worn>=0){ int u=b->worn; b->worn=-1; sendhome(w,u); }
  b->at=b->home; b->prev=b->at; b->stun=30; b->caught++; b->wanted=0; b->busy=0; b->illegal=0; b->mask=0; b->gate=0; b->idle=0;
  for(int k=FG;k<FD;k++){ w->b[k].note[p]=0; if(w->b[k].chase==p){ w->b[k].chase=-1; w->b[k].busy=0; } }
  REWARD_P[p]-=1;
  if(b->caught>=3) b->stun=255;
}
static void escape(World*w,int p,int m){ Body*b=&w->b[p]; if(b->free||!b->on) return; unhide(w,p); b->free=1; if(m&M_CART) b->gate=m&M_PUSHED?G_PUSHED:G_CART; b->mask|=m; w->nesc++; ev(w,E_ESCAPE,p,b->mask,b->at,0); REWARD_ESC|=1<<p; b->busy=1;
  for(int k=FG;k<FD;k++) if(w->b[k].chase==p){ w->b[k].chase=-1; w->b[k].busy=0; } }

// ---- 할 수 있는 일 늘어놓기 ----
static Cand CA[MC]; static int NCA;
static inline void addc(int v,int tg,int it,int st,int aux){ if(NCA<MC){ Cand*c=&CA[NCA++]; c->verb=v;c->tgt=tg;c->item=it;c->stand=st;c->dist=st>=0?DIST[st]:0;c->aux=aux; } }
static int climbspot(World*w,int i,int p,int*o_out){ // 밟을 것이 곁에 있는 울타리 칸
  int best=-1,bd=INF; for(int s=0;s<VSEGN[i];s++){ int f=VSEG[i][s]; for(int d=0;d<4;d++){ int a=nb(f,d),z=nb(f,d^1); if(a<0||z<0||DIST[a]>=bd||!isfloor(w->terr[z])||w->bmap[z]||w->dmap[z]) continue;
      int ok=0; for(int q=0;q<w->no&&!ok;q++){ Obj*o=&w->o[q]; if((PROP[o->k]&P_STEP)&&o->by<0&&cheb(o->at,a)<=1&&isfloor(w->terr[o->at])&&los(w,a,o->at)) ok=1; }
      for(int q=0;q<NPR&&!ok;q++) if(q!=p&&w->b[q].on&&!w->b[q].free&&w->b[q].idle&&w->b[q].in<0&&!w->b[q].vent&&!w->b[q].stun&&cheb(w->b[q].at,a)<=1) ok=2;
      if(ok){ bd=DIST[a]; best=a; *o_out=z|(ok==2?1024:0); } } } return best; }
static void cands_p(World*w,int p){
  Body*b=&w->b[p]; NCA=0; flood(w,p,b->at);
  if(b->vent){ addc(V_WAIT,-1,-1,-1,0); for(int i=0;i<w->no;i++){ Obj*o=&w->o[i]; if(o->k==K_VENT&&o->param==w->o[b->vent-1].param) addc(V_CRAWL,i,-1,o->at,manh(o->at,b->at)); } return; }
  if(b->in>=0){ addc(V_WAIT,-1,-1,-1,0); addc(V_WAITL,-1,-1,-1,0); addc(V_LEAVE,-1,-1,-1,0); return; }
  addc(V_WAIT,-1,-1,-1,0); addc(V_WAITL,-1,-1,-1,0);
  int out=-1,od=INF; for(int i=0;i<N;i++) if(w->terr[i]==OUT&&DIST[i]<od){od=DIST[i];out=i;} if(out>=0) addc(V_OUT,-1,-1,out,0);
  int bulky=heldbulky(w,b), full=b->hold[0]!=-1&&b->hold[1]!=-1, none=0;
  for(int h=0;h<2;h++) if(b->hold[h]>=0&&w->o[b->hold[h]].k==K_UNIFORM&&b->worn<0) addc(V_WEAR,-1,b->hold[h],-1,0);
  for(int i=0;i<w->no;i++){ Obj*o=&w->o[i]; int k=o->k,pr=PROP[k]; if(o->by>=0) { if(ISG(o->by)&&!full){ int s=reach(w,w->b[o->by].at); if(s>=0) addc(V_TAKE,i,-1,s,1);} continue; }
    int s=reach(w,o->at); if(k!=K_FENCE&&s<0) continue;
    if(pr&P_CARRY){ if(pr&P_BULKY?!bulky:!full) addc(V_TAKE,i,-1,s,0); }
    if((pr&P_HIDE)&&!bulky&&!o->occ){ int a=-1,ad=INF; for(int d=0;d<4;d++){int n=nb(o->at,d); if(n>=0&&DIST[n]<ad){ad=DIST[n];a=n;}} if(a>=0) addc(V_ENTER,i,-1,a,0); }
    if(k==K_VENT&&o->st&&!bulky&&DIST[o->at]<INF) addc(V_ENTER,i,-1,o->at,0);
    if((k==K_FUSE&&!w->dark)||(k==K_ALARM&&!w->fire&&!w->dark)) addc(V_PRESS,i,-1,s,0);
    if(k==K_FENCE&&!bulky){ int z=0,a=climbspot(w,i,p,&z); if(a>=0) addc(V_CLIMB,i,-1,a,z); }
    if(k==K_FENCE&&s>=0&&(w->b[0].on+w->b[1].on+w->b[2].on)>1) addc(V_GOTO,i,-1,s,0); // 친구가 밟고 올라설 수 있게 울타리 앞에 서 있기
    if((pr&P_DOOR)&&k!=K_DOOR&&!pass(w,p,o->at)) addc(V_GOTO,i,-1,s,0);
    for(int h=0;h<2;h++){ int it=b->hold[h]; if(it<0) continue; int ik=w->o[it].k;
      if(h==1&&b->hold[0]>=0&&w->o[b->hold[0]].k==ik) continue;
      if(ik==K_SPOON&&((k==K_VENT&&!o->st)||(k==K_BRICK&&w->terr[o->at]==BRICKW))&&s!=o->at+(k==K_BRICK?0:N)) { if(k==K_BRICK){ int a=-1,ad=INF; for(int d=0;d<4;d++){int n=nb(o->at,d); if(n>=0&&DIST[n]<ad){ad=DIST[n];a=n;}} if(a>=0) addc(V_DIG,i,it,a,0);} else addc(V_DIG,i,it,s,0); }
      if((PROP[ik]&P_SOFT)&&((k==K_CAM&&!o->st&&!(PROP[ik]&P_BULKY))||(k==K_BED&&!o->st&&o->param==p))) addc(V_COVER,i,it,s,0);
      if((ik==K_COOKIE||ik==K_RADIO||ik==K_SOAP||ik==K_CRATE||ik==K_CART)&&((pr&P_DOOR)||k==K_FENCE||k==K_CAM||k==K_VENT||k==K_BRICK||k==K_ALARM)) addc(V_PLACE,i,it,s,0);
      else if((pr&P_DOOR)&&o->st&&k!=K_DOOR&&!(PROP[ik]&P_BULKY)) addc(V_PLACE,i,it,s,0);
    } }
  // 울타리는 물건처럼 가운데 칸 기준으로 놓기
  for(int q=0;q<MB;q++){ Body*c=&w->b[q]; if(q==p||!c->on||c->free) continue; if(ISP(q)&&(c->in>=0||c->vent||c->stun)) continue; if(ISG(q)) continue; int s=throwspot(w,c->at); if(s<0) continue;
    for(int h=0;h<2;h++){ int it=b->hold[h]; if(it<0) continue; int ik=w->o[it].k; if(ISD(q)? ik==K_COOKIE : (!(PROP[ik]&P_BULKY)&&(c->hold[0]==-1||c->hold[1]==-1))) addc(V_GIVE,100+q,it,s,0); } }
}
static void cands_g(World*w,int g){
  Body*b=&w->b[g]; NCA=0; flood(w,g,b->at); addc(V_WAIT,-1,-1,-1,0);
  if(b->nk&&b->nage<40){ int s=reach(w,b->nz); if(s>=0) addc(V_NOISE,-1,-1,s,0); }
  for(int i=0;i<w->no;i++){ Obj*o=&w->o[i]; int k=o->k; if(k==K_NONE||k==K_COOKIE||k==K_SOAP||k==K_RADIO||k==K_CRATE||k==K_SHEET) continue;
    int at=(PROP[k]&P_CARRY)&&k!=K_CART?o->home:o->at; if(o->by>=0&&k==K_CART) continue; if((PROP[k]&P_CARRY)&&o->home<0) continue; int s=reach(w,at); if(s<0) continue;
    if((PROP[k]&P_DOOR)){ if(k!=K_DOOR) addc(V_STAND,i,-1,s,0); } else if(k==K_FENCE||k==K_ALARM) addc(V_STAND,i,-1,s,0); else addc(V_INSPECT,i,-1,s,0); }
  for(int p=0;p<NPR;p++){ Body*c=&w->b[p]; if(c->on&&!c->free&&c->in<0&&!c->vent&&!c->stun&&gsees(w,g,c->at)){ int s=reach(w,c->at); if(s>=0) addc(V_CHECK,100+p,-1,s,0); } }
}
static void begin(World*w,int id,Cand*c){ Body*b=&w->b[id]; b->verb=c->verb;b->tgt=c->tgt;b->item=c->item;b->phase=0;b->timer=0;b->age=0;b->busy=1;b->illegal=0;b->idle=0;b->plen=b->ppos=0;b->start=c->aux;
  if(c->stand>=0&&!b->vent) setpath(b,b->at,c->stand); if(w->rec) ev(w,E_DECIDE,id,c->verb,c->tgt,c->item); }

static void opened(World*w,int id,int t){ int d=w->dmap[t]; if(!d) return; Obj*o=&w->o[d-1]; Body*b=&w->b[id];
  if(ISP(id)&&o->k!=K_DOOR){ int own=o->k==K_LOCK?haskey(w,b):(disguised(w,id)&&!w->dark); int fresh=b->at!=t;
    if(own){ b->gate=o->k==K_LOCK?G_KEY:G_UNI; b->mask|=o->k==K_LOCK?M_KEY:M_UNIFORM; if(!o->st) ev(w,o->k==K_LOCK?E_KEYDOOR:E_EDOOR,id,d-1,0,0); }
    else if(w->fire&&o->k==K_EDOOR){ b->gate=G_ALARM; b->mask|=M_ALARM; ev(w,E_ALARMDOOR,id,d-1,0,0); }
    else if(wedged(w,t)){ b->gate=G_WEDGE; b->mask|=M_WEDGE; ev(w,E_TAIL,id,d-1,1,0); }
    else { b->gate=G_TAIL; b->mask|=M_TAIL; ev(w,E_TAIL,id,d-1,0,0); } }
  if(o->st<4) o->st=4; }
static int stepto(World*w,int id,int d){ Body*b=&w->b[id]; int n=nb(b->at,d); b->dir=d; if(n<0||!pass(w,id,n)) return 0; opened(w,id,n); b->prev=b->at; b->at=n;
  if(heldbulky(w,b)){ Obj*o=&w->o[b->hold[0]]; o->at=n; for(int p=0;p<NPR;p++) if(o->occ>>p&1) w->b[p].at=n; if((w->t&7)==0) emit(w,n,3,Z_THUD,id); }
  for(int i=0;i<w->no;i++) if(w->o[i].k==K_SOAP&&w->o[i].by<0&&w->o[i].at==n&&w->o[i].st==1&&!ISD(id)){ b->stun=ISG(id)?14:8; w->o[i].st=0; w->o[i].wasby=w->o[i].wasby; ev(w,E_SLIP,id,i,w->o[i].wasby,0); emit(w,n,5,Z_THUD,id); if(ISG(id)&&w->o[i].wasby>=0) w->b[w->o[i].wasby].mask|=M_SOAP; }
  if(ISP(id)&&w->terr[n]==HOLE){ b->gate=G_HOLE; b->mask|=M_HOLE; ev(w,E_HOLE,id,n,0,0); }
  if(ISP(id)&&w->terr[n]==OUT){ if(b->hold[0]>=0&&w->o[b->hold[0]].k==K_CART) for(int p=0;p<NPR;p++) if(w->o[b->hold[0]].occ>>p&1){ b->mask|=M_BUDDY; escape(w,p,M_CART|M_PUSHED|M_BUDDY|b->mask); }
    escape(w,id,b->mask&(M_HOLE|M_FENCE|M_VENT|M_KEY|M_UNIFORM|M_TAIL|M_ALARM|M_WEDGE)?0:M_WALK); }
  return 1; }

// ---- 일의 결과 ----
static void done(Body*b){ b->busy=0; b->illegal=0; b->idle=0; }
static void act_p(World*w,int p){
  Body*b=&w->b[p]; Obj*o=b->tgt>=0&&b->tgt<100?&w->o[b->tgt]:0; b->timer++;
  switch(b->verb){
  case V_WAIT: case V_WAITL: b->idle=1; if(b->in>=0&&w->o[b->in].k==K_CART&&w->cartst==1&&b->timer>=8){ if(b->timer>150) done(b); return; } if(b->timer>=(b->verb==V_WAIT?8:b->in>=0?60:30)) done(b); return;
  case V_LEAVE: { int c=b->in; int s=freespot(w,p,w->o[c].at); if(w->o[c].by>=0||s<0){ if(b->timer>6) done(b); return; } unhide(w,p); b->at=s; ev(w,E_LEAVE,p,c,0,0); done(b); return; }
  case V_WEAR: b->illegal=1; if(b->timer>=4){ for(int h=0;h<2;h++) if(b->hold[h]==b->item) b->hold[h]=-1; b->worn=b->item; ev(w,E_WEAR,p,b->item,0,0); done(b);} return;
  case V_OUT: done(b); return;
  case V_GOTO: b->idle=1; if(b->timer>=(o&&o->k==K_FENCE?12:2)) done(b); return;
  case V_TAKE: { int steal=o->by>=0; if(steal){ if(!ISG(o->by)||!canreach(w,b->at,w->b[o->by].at)){ done(b); return; } if(gsees(w,o->by,b->at)){ if(b->timer>6) done(b); return; } b->illegal=1; }
      else { if(!canreach(w,b->at,o->at)||(o->k==K_CART&&0)){ done(b); return; } b->illegal=(PROP[o->k]&P_CONTRA)?1:0; }
      if(b->timer<(steal?4:2)) return; int by=o->by; if(!steal&&(PROP[o->k]&P_BULKY)){ if(heldbulky(w,b)){done(b);return;} for(int h=0;h<2;h++) letgo(w,b,h,b->at); bmapset(w,b->tgt,0); b->hold[0]=b->tgt; b->hold[1]=-2; if(o->k==K_CART){ w->cartst=0; } if(o->occ){ ev(w,E_PUSH,p,b->tgt,o->occ,0); } }
      else { int h=b->hold[0]==-1?0:b->hold[1]==-1?1:-1; if(h<0){done(b);return;} b->hold[h]=b->tgt; if(by>=0){ w->b[by].hold[0]=-1; w->b[by].lostkey=60; w->b[by].keyid=b->tgt; } }
      o->by=p; o->at=b->at; o->st=0; ev(w,steal?E_STEAL:E_TAKE,p,b->tgt,by,0); done(b); return; }
  case V_ENTER: if(o->k==K_VENT){ b->illegal=1; if(b->timer<3) return; if(!o->st){done(b);return;} b->vent=b->tgt+1; b->mask|=M_VENT; ev(w,E_ENTER,p,b->tgt,0,0); done(b); return; }
      if(o->by>=0||o->occ||manh(o->at,b->at)>1){ done(b); return; } b->illegal=1; if(b->timer<2) return; o->occ|=1<<p; b->in=b->tgt; b->at=o->at; ev(w,E_ENTER,p,b->tgt,0,0); done(b); return;
  case V_PRESS: b->illegal=1; if(b->timer<2) return; if(o->k==K_FUSE){ w->dark=1; w->darkt=100; o->st=1; b->mask|=M_FUSE; ev(w,E_FUSE,p,b->tgt,0,0); for(int q=0;q<MB;q++) if(w->b[q].on&&q!=p&&!ISD(q)) w->b[q].busy=w->b[q].chase>=0; }
      else if(!w->dark){ w->fire=28; b->mask|=0; emit(w,o->at,99,Z_ALARM,p); ev(w,E_ALARM,p,b->tgt,0,0); for(int i=0;i<w->no;i++) if(w->o[i].k==K_EDOOR) w->o[i].st=28; for(int q=0;q<NPR;q++) if(q!=p&&w->b[q].idle) w->b[q].busy=0; } done(b); return;
  case V_CLIMB: b->illegal=1; if(b->timer<7) return; { int z=0; DIST[0]=0; int best=0; flood(w,p,b->at); best=climbspot(w,b->tgt,p,&z); if(best!=b->at){ done(b); return; } b->gate=G_FENCE; b->mask|=M_FENCE|(z&1024?M_BUDDY:0); if(z&1024) for(int q=0;q<NPR;q++) if(q!=p&&w->b[q].idle&&cheb(w->b[q].at,b->at)<=1) w->b[q].mask|=M_BUDDY; z&=1023; ev(w,E_CLIMB,p,b->tgt,b->at,z); b->prev=b->at; b->at=z; emit(w,z,3,Z_THUD,p); if(w->terr[z]==OUT) escape(w,p,0); done(b); return; }
  case V_DIG: b->illegal=1; if(o->k==K_BRICK?w->terr[o->at]!=BRICKW:o->st){ done(b); return; } o->hp--; if((b->timer&3)==0) emit(w,o->at,4,Z_DIG,p);
      if(o->hp<=0){ if(o->k==K_BRICK){ w->terr[o->at]=HOLE; ev(w,E_DUG,p,b->tgt,0,0);} else { o->st=1; ev(w,E_UNSCREW,p,b->tgt,0,0);} done(b);} else if(b->timer>=20) done(b); return;
  case V_COVER: b->illegal=o->k==K_CAM; if(b->timer<3) return; { int i=b->item; if(o->st){done(b);return;} for(int h=0;h<2;h++) if(b->hold[h]==i) b->hold[h]=-1; if(b->hold[1]==-2) b->hold[1]=-1; Obj*it=&w->o[i]; it->by=-1; it->at=o->at; if(PROP[it->k]&P_BULKY){ int s=freespot(w,100,b->at); it->at=s<0?b->at:s; bmapset(w,i,1);} o->st=1; o->wasby=p;
      if(o->k==K_CAM){ b->mask|=M_COVER; ev(w,E_COVER,p,b->tgt,i,0);} else ev(w,E_DUMMY,p,b->tgt,i,0); done(b); return; }
  case V_GIVE: { Body*c=&w->b[b->tgt-100]; if(!canthrow(w,b->at,c->at)){done(b);return;} if(b->timer<2) return; int i=b->item,h=b->hold[0]==i?0:1; if(b->hold[h]!=i){done(b);return;}
      if(ISD(b->tgt-100)){ b->hold[h]=-1; w->o[i].by=-1; w->o[i].at=-1; w->o[i].st=9; c->stun=40; c->chase=-1; c->friendly|=1<<p; b->mask|=M_COOKIE; ev(w,E_EAT,b->tgt-100,i,p,0); done(b); return; }
      int ch=c->hold[0]==-1?0:c->hold[1]==-1?1:-1; if(ch<0||c->in>=0||c->vent){done(b);return;} b->hold[h]=-1; c->hold[ch]=i; w->o[i].by=b->tgt-100; b->mask|=M_BUDDY; c->mask|=M_BUDDY; c->busy=0; ev(w,E_GIVE,p,i,b->tgt-100,0); done(b); return; }
  case V_PLACE: { if(b->timer<2) return; int i=b->item,h=b->hold[0]==i?0:1; if(b->hold[h]!=i){done(b);return;} int s=b->at; Obj*it=&w->o[i];
      if(PROP[it->k]&P_BULKY){ int s2=freespot(w,100,b->at); int best=-1,bd=INF; for(int d=0;d<4;d++){ int n=nb(b->at,d); if(n>=0&&isfloor(w->terr[n])&&w->terr[n]!=OUT&&!w->bmap[n]&&!w->dmap[n]){ int dd=manh(n,o->at); if(dd<bd){bd=dd;best=n;} } } s=best>=0?best:s2; if(s<0){done(b);return;} letgo(w,b,0,s); if(it->occ) for(int q=0;q<NPR;q++) if(it->occ>>q&1) w->b[q].at=s; }
      else { if((PROP[o->k]&P_DOOR)&&o->st) s=o->at; letgo(w,b,h,s); it->wasby=p; if(it->k==K_RADIO){ it->st=1; it->hp=30; } if(it->k==K_SOAP) it->st=1; }
      ev(w,E_PLACE,p,i,b->tgt,s); done(b); return; }
  case V_CRAWL: { b->illegal=0; if(b->timer<2+b->start) { if((b->timer&3)==0) emit(w,o->at,2,Z_THUD,p); return; } if(!o->st){ if(b->timer<8+b->start) return; o->st=1; emit(w,o->at,5,Z_THUD,p);} int s=freespot(w,p,o->at); if(s<0){done(b);return;} b->vent=0; b->at=b->prev=s; ev(w,E_CRAWL,p,b->tgt,0,0); done(b); return; }
  } done(b); }
static void act_g(World*w,int g){
  Body*b=&w->b[g]; Obj*o=b->tgt>=0&&b->tgt<100?&w->o[b->tgt]:0; b->timer++;
  switch(b->verb){
  case V_WAIT: if((b->timer&3)==1) b->dir=rndb(b,4); if(b->timer>=8) done(b); return;
  case V_NOISE: b->dir=(b->timer/2)&3; if(b->timer>=6){ b->nk=0; done(b);} return;
  case V_STAND: { if(b->timer==1){ if(b->at!=o->at) for(int d=0;d<4;d++) if(nb(b->at,d)==o->at) b->dir=d^1; } else if((b->timer%5)==0) b->dir=rndb(b,4); if(b->timer>=16) done(b); return; }
  case V_CHECK: { int p=b->tgt-100; Body*c=&w->b[p]; if(c->free||c->in>=0||c->vent||c->stun||!canreach(w,b->at,c->at)){done(b);return;} c->slow=2; if(b->timer<3) return;
      int bad=c->worn>=0; for(int h=0;h<2;h++) if(c->hold[h]>=0&&(PROP[w->o[c->hold[h]].k]&P_CONTRA)) bad=1; ev(w,E_FRISK,g,p,bad,0); if(bad||c->wanted) capture(w,g,p); done(b); return; }
  case V_INSPECT: { int k=o->k; if(k==K_CART&&manh(o->at,b->at)>1){done(b);return;} if(b->timer<4) return; int found=0;
      if((PROP[k]&P_HIDE)&&o->occ){ found=1; for(int p=0;p<NPR;p++) if(o->occ>>p&1) capture(w,g,p); }
      else if(k==K_VENT&&o->st){ found=1; o->st=0; o->hp=12; ev(w,E_REPAIR,g,b->tgt,0,0); }
      else if(k==K_BRICK&&(o->hp<45)){ found=1; o->hp=45; if(w->terr[o->at]==HOLE){ int occ=0; for(int q=0;q<MB;q++) if(w->b[q].on&&w->b[q].at==o->at) occ=1; if(!occ) w->terr[o->at]=BRICKW; } ev(w,E_REPAIR,g,b->tgt,0,0); }
      else if(k==K_CAM&&o->st){ found=1; o->st=0; for(int i=0;i<w->no;i++) if(w->o[i].by<0&&w->o[i].at==o->at&&i!=b->tgt) w->o[i].at=w->o[i].home; ev(w,E_REPAIR,g,b->tgt,0,0); }
      else if(k==K_FUSE&&w->dark){ found=1; w->dark=0; o->st=0; ev(w,E_LIGHTS,g,1,0,0); }
      else if(k==K_BED&&o->st){ found=1; o->st=0; w->b[o->param].wanted=1; ev(w,E_WANTED,g,o->param,1,0); }
      else if((PROP[k]&P_CARRY)&&(o->by>=0||o->at!=o->home)&&!o->known&&!ISG(o->by)&&k!=K_CART){ found=1; o->known=1; ev(w,E_MISSING,g,b->tgt,0,0); }
      o->hp=o->hp; ev(w,E_INSPECT,g,b->tgt,found,0); done(b); return; }
  } done(b); }

static int suspicious(World*w,int p){ Body*b=&w->b[p]; int t=w->terr[b->at]; if(b->illegal) return 1; if(disguised(w,p)) return 0; if(b->worn>=0) return 1; return t==STAFF||t==OUT||t==HOLE||b->wanted||w->dmap[b->at]; }

static void cart_step(World*w){
  if(w->cart_o<0) return; Obj*o=&w->o[w->cart_o]; if(o->by>=0){ w->cartst=0; return; }
  if(w->cartst==0){ if(w->t>=w->cart0&&(w->t-w->cart0)%w->cartper==0){ World*v=w; bmapset(w,w->cart_o,0); flood(v,99,o->at); bmapset(w,w->cart_o,1); int g=-1,bd=INF; for(int i=0;i<N;i++) if(w->terr[i]==OUT&&DIST[i]<bd){bd=DIST[i];g=i;}
      if(g>=0&&bd<250){ int c=g; CARTN=bd; for(int i=bd-1;i>=0;i--){ CARTPATH[i]=c; c-=DX[FROM[c]]; } w->cartpos=0; w->cartst=1; w->cartstuck=0; ev(w,E_CARTGO,-1,w->cart_o,0,0);} } return; }
  if(w->t&1) return;
  if(w->cartst==2){ if(--w->cartt<=0){ bmapset(w,w->cart_o,0); if(w->bmap[o->home]) { w->cartt=5; bmapset(w,w->cart_o,1); return; } o->at=o->home; bmapset(w,w->cart_o,1); w->cartst=0; ev(w,E_CARTBACK,-1,w->cart_o,0,0);} return; }
  int n=CARTPATH[w->cartpos], bl=w->bmap[n]; for(int q=0;q<MB;q++) if(w->b[q].on&&!w->b[q].free&&w->b[q].in<0&&!w->b[q].vent&&w->b[q].at==n) bl=1;
  if(bl){ if(++w->cartstuck>12){ w->cartst=0; } return; } w->cartstuck=0;
  bmapset(w,w->cart_o,0); o->at=n; bmapset(w,w->cart_o,1); if(w->dmap[n]&&w->o[w->dmap[n]-1].st<8) w->o[w->dmap[n]-1].st=8;
  for(int p=0;p<NPR;p++) if(o->occ>>p&1) w->b[p].at=n;
  if(++w->cartpos>=CARTN){ for(int p=0;p<NPR;p++) if(o->occ>>p&1) escape(w,p,M_CART); w->cartst=2; w->cartt=6; } }

static void dog_step(World*w,int id){
  Body*b=&w->b[id]; if(b->stun){ b->stun--; return; }
  int best=-1,bd=8; for(int i=0;i<w->no;i++) if(w->o[i].k==K_COOKIE&&w->o[i].by<0&&w->o[i].st!=9&&w->o[i].wasby>=0&&w->o[i].at>=0&&cheb(b->at,w->o[i].at)<bd){ bd=cheb(b->at,w->o[i].at); best=i; }
  if(best>=0){ flood(w,id,b->at); int s=reach(w,w->o[best].at); if(s>=0){ if(DIST[s]<=1){ int p=w->o[best].wasby; w->o[best].at=-1; w->o[best].st=9; b->stun=40; b->chase=-1; b->friendly|=1<<p; w->b[p].mask|=M_COOKIE; ev(w,E_EAT,id,best,p,0); return; } setpath(b,b->at,s); stepto(w,id,b->path[0]); return; } }
  if(b->chase<0){ for(int p=0;p<NPR;p++){ Body*c=&w->b[p]; if(!c->on||c->free||c->stun||c->vent||(b->friendly>>p&1)) continue; int t=w->terr[c->at]; int s=c->illegal||t==STAFF||t==HOLE||c->wanted||c->worn>=0; if((s&&cheb(c->at,b->at)<=4&&los(w,b->at,c->at))||(c->in>=0&&cheb(c->at,b->at)<=2&&los(w,b->at,w->o[c->in].at))){ b->chase=p; b->lost=0; } // 숨은 죄수도 두 칸 안이면 냄새로 안다
      } }
  if(b->chase>=0){ int p=b->chase; Body*c=&w->b[p]; if(c->free||c->stun||c->vent||(b->friendly>>p&1)||cheb(c->at,b->at)>9||++b->lost>40){ b->chase=-1; return; }
    if((w->t%3)==0) emit(w,b->at,10,Z_BARK,id); flood(w,id,b->at); int s=reach(w,c->at); if(s<0){ return; } if(DIST[s]<=1&&(c->in>=0?cheb(b->at,w->o[c->in].at)<=1:canreach(w,b->at,c->at))){ if(c->in>=0){ int f=freespot(w,p,w->o[c->in].at); if(f<0) return; unhide(w,p); c->at=f; c->busy=0; } c->stun=10; ev(w,E_LICK,id,p,0,0); b->stun=50; b->chase=-1; return; } if(DIST[s]>0){ setpath(b,b->at,s); stepto(w,id,b->path[0]); } return; }
  if((w->t&3)==0){ int d=rndb(b,4),n=nb(b->at,d); if(n>=0&&cheb(n,b->home)<=2&&!w->dmap[n]&&pass(w,id,n)) stepto(w,id,d); } }

static void guard_step(World*w,int g){
  Body*b=&w->b[g]; if(b->stun){ b->stun--; return; } if(b->nage<250) b->nage++; if(b->lostkey&&--b->lostkey==0&&w->o[b->keyid].by!=g){ w->o[b->keyid].known=1; ev(w,E_MISSING,g,b->keyid,1,0); }
  for(int p=0;p<NPR;p++){ Body*c=&w->b[p]; if(!c->on||c->free||c->in>=0||c->vent||c->stun){ if(b->note[p]) b->note[p]--; continue; }
    if(gsees(w,g,c->at)){ if(suspicious(w,p)){ int d=cheb(b->at,c->at); int was=b->note[p]; b->note[p]+=d<=3?2:1; if(was==0&&b->chase<0){ ev(w,E_NOTICE,g,p,0,0);} if(b->note[p]>=4&&b->chase<0){ b->chase=p; b->lost=0; b->last=c->at; b->busy=1; if(c->busy&&c->in<0){ c->busy=0; } ev(w,E_NOTICE,g,p,1,0); } if(b->note[p]>8) b->note[p]=8; } }
    else if(b->note[p]&&(w->t&1)) b->note[p]--; }
  if(b->chase>=0){ int p=b->chase; Body*c=&w->b[p]; int vis=!c->free&&!c->vent&&gsees(w,g,c->at)&&c->in<0; if(c->free||c->stun){ b->chase=-1; b->busy=0; return; }
    if(c->in>=0&&b->lost<=1&&canreach(w,b->at,c->at)){ capture(w,g,p); return; }
    if(vis){ b->lost=0; b->last=c->at; if(disguised(w,p)&&0) b->chase=-1; } else if(++b->lost>14){ b->chase=-1; b->note[p]=0; b->busy=0; ev(w,E_LOST,g,p,0,0); return; }
    int steps=(w->t%3)==0?2:1; for(int k=0;k<steps;k++){ if(c->in<0&&!c->vent&&(vis||cheb(b->at,c->at)<=1)&&canreach(w,b->at,c->at)&&(manh(b->at,c->at)<=1)){ capture(w,g,p); return; }
      flood(w,g,b->at); int tg=vis||b->lost<4?c->at:b->last; int s=DIST[tg]<INF?tg:reach(w,tg); if(s<0||DIST[s]==0) { if(!vis&&b->lost>4) b->dir=rndb(b,4); break; } setpath(b,b->at,s); stepto(w,g,b->path[0]); if(b->stun||b->chase<0) return; }
    return; }
  if(!b->busy) return; b->age++;
  if(b->phase==0){ int walk=b->verb==V_CHECK||b->verb==V_NOISE||(w->t&1)==0;
    if(!walk) return;
    if(b->verb==V_CHECK||(b->tgt>=0&&b->tgt<100&&b->tgt==w->cart_o)){ int at=b->verb==V_CHECK?w->b[b->tgt-100].at:w->o[b->tgt].at; if(canreach(w,b->at,at)&&(b->verb==V_CHECK||manh(b->at,at)<=1)){ b->phase=1; act_g(w,g); return; } if(b->age>40||(b->verb==V_CHECK&&(w->b[b->tgt-100].in>=0||w->b[b->tgt-100].free))){ done(b); return; } flood(w,g,b->at); int s=reach(w,at); if(s<0){done(b);return;} setpath(b,b->at,s); }
    if(b->ppos<b->plen){ if(!stepto(w,g,b->path[b->ppos])){ done(b); return; } b->ppos++; if(b->ppos<b->plen) return; if(b->verb!=V_CHECK) b->phase=1; return; }
    b->phase=1; }
  act_g(w,g); }

static void pris_step(World*w,int p){
  Body*b=&w->b[p]; if(!b->on||b->free) return; if(b->stun){ if(b->stun<255) b->stun--; b->illegal=0; return; } if(!b->busy) return; b->age++; if(b->slow){ b->slow--; return; }
  if(b->phase==0){ if(b->ppos<b->plen){ if(heldbulky(w,b)&&(w->t&1)) return;
      if(b->tgt>=100||(b->verb==V_TAKE&&w->o[b->tgt].by>=0)||(b->tgt>=0&&b->tgt==w->cart_o&&w->cartst==1)){ int at=b->tgt>=100?w->b[b->tgt-100].at:w->o[b->tgt].by>=0?w->b[w->o[b->tgt].by].at:w->o[b->tgt].at; if(b->age>45){done(b);return;} if((b->verb==V_GIVE?canthrow(w,b->at,at):canreach(w,b->at,at))&&(b->verb!=V_ENTER||manh(b->at,at)<=1)){ b->phase=1; act_p(w,p); return; } if(b->age%2==0){ flood(w,p,b->at); int s=b->verb==V_GIVE?throwspot(w,at):reach(w,at); if(s<0){done(b);return;} setpath(b,b->at,s); if(!b->plen){ b->phase=1; act_p(w,p); return;} } }
      if(!stepto(w,p,b->path[b->ppos])){ done(b); return; } b->ppos++; if(b->free) return; if(b->ppos<b->plen) return; b->phase=1; return; } b->phase=1; }
  act_p(w,p); }

static void step(World*w){
  w->t++;
  for(int i=0;i<w->no;i++){ Obj*o=&w->o[i]; if(PROP[o->k]&P_DOOR){ if(o->st&&!(w->fire&&o->k==K_EDOOR)){ int hold=0; for(int q=0;q<MB;q++) if(w->b[q].on&&!w->b[q].free&&w->b[q].at==o->at) hold=1; if(w->bmap[o->at]||hold||wedged(w,o->at)) continue; o->st--; } }
    if(o->k==K_RADIO&&o->by<0&&o->st){ o->hp--; if(o->hp<=26&&(o->hp&3)==0) emit(w,o->at,11,Z_RADIO,-1); if(o->hp<=0) o->st=0; } 
    if(o->k==K_CAM&&!o->st&&!w->dark){ for(int p=0;p<NPR;p++){ Body*c=&w->b[p]; if(c->on&&!c->free&&c->in<0&&!c->vent&&!c->stun&&suspicious(w,p)&&csees(w,o,c->at)){ if(++o->hp>=3){ o->hp=-12; emit(w,c->at,99,Z_CAM,p); ev(w,E_FOUND,-1,i,p,0); } } } if(o->hp<0) o->hp++; } }
  if(w->fire) w->fire--; if(w->dark&&--w->darkt<=0){ w->dark=0; for(int i=0;i<w->no;i++) if(w->o[i].k==K_FUSE) w->o[i].st=0; ev(w,E_LIGHTS,-1,0,0,0); }
  for(int r=0;r<w->rolls;r++) if(w->t==(w->T*(r+1))/(w->rolls+1)){ ev(w,E_ROLL,-1,0,0,0); for(int p=0;p<NPR;p++){ Body*b=&w->b[p]; if(!b->on||b->free) continue; int ok=b->stun||(b->in<0&&!b->vent&&ROOM[b->at]==ROOM[b->home]); if(!ok) for(int i=0;i<w->no;i++) if(w->o[i].k==K_BED&&w->o[i].param==p&&w->o[i].st){ ok=1; b->mask|=M_DUMMY; ev(w,E_FOOLED,p,i,0,0);} if(!ok){ b->wanted=1; ev(w,E_WANTED,-1,p,0,0); } } }
  cart_step(w);
  for(int p=0;p<NPR;p++) pris_step(w,p);
  for(int g=FG;g<FD;g++) if(w->b[g].on) guard_step(w,g);
  for(int d=FD;d<MB;d++) if(w->b[d].on) dog_step(w,d);
  int left=0; for(int p=0;p<NPR;p++) if(w->b[p].on&&!w->b[p].free&&w->b[p].stun!=255) left++;
  if(!left||w->t>=w->T||(w->stopat&&w->b[w->stopat-1].free)) w->over=1; }

// ---- 감옥 짓기 ----
static void w_clear(World*w){ for(unsigned i=0;i<sizeof(World);i++) ((u8*)w)[i]=0; w->rng=12345; w->T=480; w->cart_o=-1; w->cartper=170; w->cart0=70; for(int i=0;i<N;i++) w->terr[i]=OUT; for(int i=0;i<MO;i++){ w->o[i].by=-1; w->o[i].at=-1; w->o[i].home=-1; } for(int b=0;b<MB;b++){ w->b[b].hold[0]=w->b[b].hold[1]=w->b[b].worn=w->b[b].in=w->b[b].chase=-1; } }
static int w_obj(World*w,int k,int at,int param){ if(w->no>=MO) return -1; int i=w->no++; Obj*o=&w->o[i]; o->k=k; o->at=o->home=at; o->by=-1; o->wasby=-1; o->param=param; if(k==K_VENT) o->hp=12; if(k==K_BRICK) o->hp=45;
  if(k==K_KEY&&param){ o->by=FG+param-1; o->home=-1; } if(PROP[k]&P_DOOR) w->dmap[at]=i+1; if(PROP[k]&P_BULKY) w->bmap[at]=i+1; if(k==K_CART) w->cart_o=i; return i; }
static int w_body(World*w,int id,int at){ Body*b=&w->b[id]; b->on=1; b->at=b->home=b->prev=at; b->dir=2; return id; }
static void w_finish(World*w){ // 벽돌과 울타리를 고를 수 있는 물건으로, 방 번호 매기기
  for(int i=0;i<w->no;i++) if(w->o[i].k==K_KEY&&w->o[i].by>=0){ if(w->b[w->o[i].by].on) w->b[w->o[i].by].hold[0]=i; else { w->o[i].k=K_NONE; w->o[i].by=-1; } }
  for(int i=0;i<N;i++) if(w->terr[i]==BRICKW) w_obj(w,K_BRICK,i,0);
  static u8 used[N]; for(int i=0;i<N;i++) used[i]=0;
  for(int i=0;i<N;i++) if(w->terr[i]==FENCEW&&!used[i]){ int d=(tx(i)<W-1&&w->terr[i+1]==FENCEW)?0:2; int o=w_obj(w,K_FENCE,i,0); if(o<0) break; int c=i,n=0; while(c>=0&&w->terr[c]==FENCEW&&!used[c]&&n<7){ VSEG[o][n++]=c; used[c]=1; c=nb(c,d);} VSEGN[o]=n; w->o[o].at=w->o[o].home=VSEG[o][n/2]; }
  for(int i=0;i<N;i++) ROOM[i]=0; NROOM=0; for(int i=0;i<N;i++) if(isfloor(w->terr[i])&&!w->dmap[i]&&!ROOM[i]){ NROOM++; int h=0,e=0; Q[e++]=i; ROOM[i]=NROOM; while(h<e){ int c=Q[h++]; for(int d=0;d<4;d++){int n=nb(c,d); if(n>=0&&!ROOM[n]&&isfloor(w->terr[n])&&!w->dmap[n]){ROOM[n]=NROOM;Q[e++]=n;}} } } }
