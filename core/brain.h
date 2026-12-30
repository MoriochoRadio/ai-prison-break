// 두뇌: 할 수 있는 일마다 점수를 매겨 하나를 고르고, 결과로 점수를 고칩니다(PPO).
// 큰 두뇌(net)는 어느 감옥에서나 통하는 요령, 표(table)는 이 감옥에서만 통하는 기억입니다.
#pragma once
#include "jail.h"
#define NS 96
#define NC 620
#define HID 48
#define TB 16
#define NTB (1<<TB)
#define MAXD 24000
#define MAXCP 900000
#define MF 14
typedef struct { float Ws[NS][HID], Wc[NC][HID], v[HID], Vs[NS][HID], vv[HID], vb; } Net;
#define NPAR ((int)(sizeof(Net)/4))
static Net net[2], gnet; static Net adam_m[2], adam_v[2]; static int adam_t[2];
static float TP[2][NTB], TA[2][NTB], TV[2][NTB];
typedef struct { u8 nf; u16 f[MF]; u32 tb[3]; } CF;
typedef struct { u8 role, body, ns, nc, act; i16 t; u16 s[36]; int co, next; u32 key; float logp, val, rew, adv, ret; } Dec;
static Dec D[MAXD]; static int ND; static CF CP[MAXCP]; static int NCP;
static u32 RS=777; static inline u32 r32(){ RS^=RS<<13; RS^=RS>>17; RS^=RS<<5; return RS; } static inline float rf(){ return (r32()>>8)/16777216.0f; }
static float gaussish(){ return (rf()+rf()+rf()+rf()-2.0f)*1.732f; }
static inline u32 hh(u32 a,u32 b){ a^=b+0x9e3779b9u+(a<<6)+(a>>2); a*=0x85ebca6bu; a^=a>>13; return a; }

// 설정
static float C_lr=2.5e-3f, C_tlr=0.08f, C_ent[2]={0.02f,0.02f}, C_gam=0.9975f, C_lam=0.93f, C_clip=0.2f, C_cur=0.05f, C_early=0, C_buddy=0.5f, C_catch=0.05f, C_table=1, C_net=1; static int C_epochs=3, C_mb=256, C_learnmask=3, LOWRATE=1; static int C_warm=6, WARM[2]; // 차례 첫머리 몇 묶음은 값만 배움
 static float C_comf=0.3f, RATE;

static i16 LASTI[MO]; static u8 DID[NPR][64]; static u8 VIS[1<<13]; // 오늘 가 본 상황
#define NCNT (1<<18)
static u16 CNT[NCNT]; static u32 PRISON=1;

static int known_guard(World*w,int p,int g){ Body*b=&w->b[p],*c=&w->b[g]; if(!c->on) return 0; int d=cheb(b->at,c->at); if(d<=4) return 1; if(b->vent||b->in>=0) return d<=6; return !w->dark&&d<=12&&los(w,b->at,c->at); }
static inline int db(int d){ return d<=1?0:d<=4?1:d<=9?2:d<=18?3:4; }
static u32 sitkey(World*w,int p){ Body*b=&w->b[p]; u32 h=hh(PRISON,p); h=hh(h,b->vent?200:b->in>=0?100+b->in:ROOM[b->at]?ROOM[b->at]:90);
  int k0=b->hold[0]>=0?w->o[b->hold[0]].k:0,k1=b->hold[1]>=0?w->o[b->hold[1]].k:0; if(k0<k1){int t=k0;k0=k1;k1=t;} h=hh(h,k0*32+k1); h=hh(h,(b->worn>=0)|(w->dark<<1)|((w->fire>0)<<2)|(b->wanted<<3));
  for(int i=0;i<w->no;i++){ Obj*o=&w->o[i]; int k=o->k; if((k==K_BRICK&&w->terr[o->at]==HOLE)||((k==K_VENT||k==K_CAM||k==K_BED)&&o->st)) h=hh(h,1000+i); if((k==K_CRATE||(k==K_CART&&w->cartst==0))&&o->by<0&&o->at!=o->home) h=hh(h,5000+i*200+tx(o->at)/3+10*(ty(o->at)/3)); if(o->occ) h=hh(h,3000+i*8+o->occ); }
  for(int q=0;q<NPR;q++) if(w->b[q].free) h=hh(h,7000+q); return h; }
#define SF(i) do{ if(d->ns<36) d->s[d->ns++]=(i); }while(0)
#define CFA(i) do{ if(c->nf<MF) c->f[c->nf++]=(i); }while(0)
static int leadsout(World*w,Obj*o){ for(int d=0;d<4;d++){ int n=nb(o->at,d); if(n>=0&&w->terr[n]==OUT) return 1; } return 0; }
static void feat_p(World*w,int p,Dec*d){
  Body*b=&w->b[p]; d->ns=0; int left=(w->T-w->t)*6/w->T; SF(left>5?5:left); if(w->dark) SF(6); if(w->fire) SF(7); if(b->wanted) SF(8); if(b->worn>=0) SF(disguised(w,p)?9:10);
  int watched=0,nd=99; u8 kg[NGU]; for(int g=0;g<NGU;g++){ kg[g]=known_guard(w,p,FG+g); if(kg[g]){ int x=cheb(b->at,w->b[FG+g].at); if(x<nd) nd=x; if(b->in<0&&!b->vent&&gsees(w,FG+g,b->at)) watched=1; if(w->b[FG+g].chase==p) SF(12); } }
  if(watched) SF(11); if(b->in>=0) SF(w->o[b->in].k==K_CART?14:13); if(b->vent) SF(15); if(w->cartst==1) SF(16); SF(17+(b->caught>2?2:b->caught));
  for(int h=0;h<2;h++) if(b->hold[h]>=0) SF(20+w->o[b->hold[h]].k); { int tt=w->terr[b->at]; SF(tt==OUT?40:tt==HOLE?41:tt-FLOOR+42); } if(ROOM[b->at]==ROOM[b->home]) SF(45); SF(46+(nd==99?0:nd<=3?1:nd<=6?2:nd<=10?3:4));
  if(w->cart_o>=0){ int x=w->cart0-w->t; while(x<0) x+=w->cartper; SF(x<20?52:x<60?53:54);} else SF(51);
  if(w->rolls){ int x=99999; for(int r=0;r<w->rolls;r++){ int y=w->T*(r+1)/(w->rolls+1)-w->t; if(y>=0&&y<x) x=y; } SF(x==99999?55:x<25?56:x<70?57:58);}
  int np=0; for(int q=0;q<NPR;q++) if(q!=p&&w->b[q].on){ np++; Body*c=&w->b[q]; if(c->free) SF(60); else { if(c->in>=0) SF(61); if(cheb(c->at,b->at)<=2) SF(62); if(c->stun) SF(63); for(int h=0;h<2;h++) if(c->hold[h]>=0) SF(30+w->o[c->hold[h]].k); } } if(np) SF(64);
  for(int g=FD;g<MB;g++) if(w->b[g].on){ if(w->b[g].friendly>>p&1) SF(66); else if(!w->b[g].stun&&cheb(w->b[g].at,b->at)<=6) SF(67); }
  for(int i=0;i<w->no;i++) if(w->o[i].k==K_BED&&w->o[i].param==p&&w->o[i].st) SF(59);
  SF(70+p); u32 key=sitkey(w,p); d->key=key; u32 rk=hh(hh(PRISON,p*7+1),b->vent?200:b->in>=0?100+b->in:ROOM[b->at]); rk=hh(rk,(b->hold[0]>=0?w->o[b->hold[0]].k:0)+32*(b->hold[1]>=0?w->o[b->hold[1]].k:0)+1024*(b->worn>=0)+2048*(w->dark)+4096*(w->fire>0));
  d->nc=NCA; d->co=NCP; for(int i=0;i<NCA;i++){ CF*c=&CP[NCP++]; Cand*a=&CA[i]; c->nf=0; int k=0,at=-1; Obj*o=0; if(a->tgt>=100){ k=ISD(a->tgt-100)?20:19; at=w->b[a->tgt-100].at; } else if(a->tgt>=0){ o=&w->o[a->tgt]; k=o->k; at=o->by>=0?w->b[o->by].at:o->at; } else if(a->verb==V_OUT) at=a->stand;
    CFA(a->verb*21+(k>20?20:k)); int ik=a->item>=0?w->o[a->item].k:0; if(ik){ CFA(400+ik); CFA(490+(hh(a->verb*64+k,ik)&127)); }
    if(a->stand>=0) CFA(410+db(a->dist)); if(at>=0){ int tt=w->terr[at]; CFA(415+(tt>7?7:tt)); if(o&&k>=K_DOOR&&leadsout(w,o)) CFA(424);
      int gd=99,sees=0; for(int g=0;g<NGU;g++) if(kg[g]){ int x=cheb(at,w->b[FG+g].at); if(x<gd) gd=x; if(gsees(w,FG+g,a->stand>=0?a->stand:at)) sees=1; } CFA(425+(gd==99?0:gd<=2?1:gd<=5?2:3)); if(sees) CFA(429); if(ROOM[at]==ROOM[b->at]) CFA(430); if(o&&o->by>=0) CFA(431);
      if(o&&(k==K_BRICK||k==K_VENT)){ int mx=k==K_BRICK?45:12,hp=o->hp; CFA(432+(hp>=mx?0:hp*2>mx?1:2)); } }
    int dk=(a->verb*5+(a->tgt+1)*3+ik*11)&63; CFA(436+(DID[p][dk]>2?2:DID[p][dk])); if(o&&o->occ) CFA(440); if(o&&a->tgt==w->cart_o) CFA(441+w->cartst);
    u32 ah=hh(a->verb*131+a->tgt+1,ik); c->tb[0]=hh(hh(PRISON,p+11),ah)&(NTB-1); c->tb[1]=hh(rk,ah)&(NTB-1); c->tb[2]=hh(key,ah)&(NTB-1); } }
static void feat_g(World*w,int g,Dec*d){
  Body*b=&w->b[g]; d->ns=0; int left=(w->T-w->t)*6/w->T; SF(left>5?5:left); if(w->dark) SF(6); if(w->fire) SF(7); int nk=b->nk&&b->nage<40?b->nk:0; SF(8+nk); SF(16+g-FG); SF(20+(w->nesc>2?2:w->nesc)); if(w->cartst==1) SF(23);
  if(w->cart_o>=0){ int x=w->cart0-w->t; while(x<0) x+=w->cartper; SF(x<20?24:x<60?25:26);} int see=0; for(int p=0;p<NPR;p++) if(w->b[p].on&&!w->b[p].free&&w->b[p].in<0&&!w->b[p].vent&&gsees(w,g,w->b[p].at)) see|=w->b[p].worn>=0?2:1; if(see&1) SF(27); if(see&2) SF(28); int miss=0; for(int i=0;i<w->no;i++) if(w->o[i].known) miss=1; if(miss) SF(29); { int tt=w->terr[b->at]; SF(tt>=FLOOR?30+tt-FLOOR:34); }
  d->key=hh(hh(PRISON,g*31),(w->t/60)*64+nk*4+(w->dark)*2+w->nesc*512); u32 ck=hh(hh(PRISON,g*31+5),nk*8+w->dark*4+(w->fire>0)*2+(w->cartst==1));
  d->nc=NCA; d->co=NCP; for(int i=0;i<NCA;i++){ CF*c=&CP[NCP++]; Cand*a=&CA[i]; c->nf=0; int k=0,at=-1; Obj*o=0; if(a->tgt>=100){ k=19; at=w->b[a->tgt-100].at; } else if(a->tgt>=0){ o=&w->o[a->tgt]; k=o->k; at=(PROP[k]&P_CARRY)&&k!=K_CART?o->home:o->at; } else if(a->verb==V_NOISE) at=b->nz;
    CFA(a->verb*21+(k>20?20:k)); if(a->stand>=0) CFA(410+db(a->dist)); if(at>=0){ int tt=w->terr[at]; CFA(415+(tt>7?7:tt)); if(ROOM[at]==ROOM[b->at]) CFA(430); }
    if(a->verb==V_NOISE) CFA(450+b->nk); if(a->verb==V_CHECK){ Body*c2=&w->b[a->tgt-100]; CFA(460+(c2->worn>=0)); if(w->terr[c2->at]==STAFF) CFA(462); if(heldbulky(w,c2)) CFA(463); if(c2->wanted) CFA(464); }
    if(o){ int li=w->t-LASTI[a->tgt]; CFA(425+(li<30?0:li<90?1:li<200?2:3)); if(k>=K_DOOR&&leadsout(w,o)) CFA(424); int see2=gsees(w,g,o->at>=0?o->at:at)||cheb(b->at,at)<=2; if(see2){ if((k==K_CAM||k==K_FUSE)&&o->st) CFA(431); if((PROP[k]&P_CARRY)&&(o->by>=0||o->at!=o->home)&&!o->known) CFA(431); if((k==K_BRICK&&(o->hp<45)&&cheb(b->at,at)<=2)||(k==K_VENT&&o->st)) CFA(431); } if(k==K_FUSE&&w->dark) CFA(432); if(k==K_CART) CFA(441+w->cartst); int oth=0; for(int q=FG;q<FD;q++) if(q!=g&&w->b[q].on&&w->b[q].busy&&w->b[q].tgt==a->tgt) oth=1; if(oth) CFA(433); }
    u32 ah=a->verb*131+a->tgt+1; c->tb[0]=hh(hh(PRISON,g+77),ah)&(NTB-1); c->tb[1]=hh(ck,ah)&(NTB-1); c->tb[2]=hh(hh(PRISON,g*9+(w->t/80)*100+3333),ah)&(NTB-1); } }

static float HS[HID], LG[MC], PR[MC];
static float forward(Dec*d,int r){ // 점수와 값
  Net*n=&net[r]; float vh[HID]; for(int j=0;j<HID;j++){HS[j]=0;vh[j]=0;} for(int i=0;i<d->ns;i++){ float*a=n->Ws[d->s[i]],*b=n->Vs[d->s[i]]; for(int j=0;j<HID;j++){HS[j]+=a[j];vh[j]+=b[j];} }
  float V=n->vb; for(int j=0;j<HID;j++) V+=(vh[j]>0?vh[j]:0)*n->vv[j]; if(C_table) V+=TV[r][d->key&(NTB-1)];
  float mx=-1e9f; for(int c=0;c<d->nc;c++){ CF*q=&CP[d->co+c]; float h[HID]; for(int j=0;j<HID;j++) h[j]=HS[j]; for(int i=0;i<q->nf;i++){ float*a=n->Wc[q->f[i]]; for(int j=0;j<HID;j++) h[j]+=a[j]; } float s=0; for(int j=0;j<HID;j++) s+=(h[j]>0?h[j]:0)*n->v[j]; if(C_table) s+=TP[r][q->tb[0]]+TP[r][q->tb[1]]+TP[r][q->tb[2]]; LG[c]=s; if(s>mx) mx=s; }
  float z=0; for(int c=0;c<d->nc;c++){ PR[c]=fexp(LG[c]-mx); z+=PR[c]; } for(int c=0;c<d->nc;c++) PR[c]/=z; return V; }
// 손실의 기울기: 정책 dl[], 값 dv
static void backward(Dec*d,int r,float*dl,float dv){
  Net*n=&net[r],*g=&gnet; float vh[HID],gs[HID]; for(int j=0;j<HID;j++){vh[j]=0;gs[j]=0;} for(int i=0;i<d->ns;i++){ float*b=n->Vs[d->s[i]]; for(int j=0;j<HID;j++) vh[j]+=b[j]; }
  g->vb+=dv; float gv[HID]; for(int j=0;j<HID;j++){ float a=vh[j]>0; g->vv[j]+=dv*vh[j]*a; gv[j]=dv*n->vv[j]*a; } for(int i=0;i<d->ns;i++){ float*b=g->Vs[d->s[i]]; for(int j=0;j<HID;j++) b[j]+=gv[j]; }
  for(int c=0;c<d->nc;c++){ float e=dl[c]; if(e<1e-6f&&e>-1e-6f) continue; CF*q=&CP[d->co+c]; float h[HID],gh[HID]; for(int j=0;j<HID;j++) h[j]=HS[j]; for(int i=0;i<q->nf;i++){ float*a=n->Wc[q->f[i]]; for(int j=0;j<HID;j++) h[j]+=a[j]; }
    for(int j=0;j<HID;j++){ float a=h[j]>0; g->v[j]+=e*h[j]*a; gh[j]=e*n->v[j]*a; gs[j]+=gh[j]; } for(int i=0;i<q->nf;i++){ float*a=g->Wc[q->f[i]]; for(int j=0;j<HID;j++) a[j]+=gh[j]; }
    if(C_table) for(int k=0;k<3;k++){ int x=q->tb[k]; TA[r][x]=TA[r][x]*0.999f+e*e; TP[r][x]-=C_tlr*e/(FSQRT(TA[r][x])+0.3f); if(TP[r][x]>8)TP[r][x]=8; if(TP[r][x]<-8)TP[r][x]=-8; } }
  for(int i=0;i<d->ns;i++){ float*a=g->Ws[d->s[i]]; for(int j=0;j<HID;j++) a[j]+=gs[j]; }
  if(C_table){ int x=d->key&(NTB-1); TV[r][x]-=C_tlr*0.6f*dv; } }
static void netinit(int r){ float*p=(float*)&net[r]; for(int i=0;i<NPAR;i++) p[i]=0; Net*n=&net[r]; for(int i=0;i<NS;i++)for(int j=0;j<HID;j++){ n->Ws[i][j]=gaussish()*0.12f; n->Vs[i][j]=gaussish()*0.2f; } for(int i=0;i<NC;i++)for(int j=0;j<HID;j++) n->Wc[i][j]=gaussish()*0.2f; for(int j=0;j<HID;j++){ n->v[j]=gaussish()*0.02f; n->vv[j]=gaussish()*0.02f; }
  float*a=(float*)&adam_m[r],*b=(float*)&adam_v[r]; for(int i=0;i<NPAR;i++)a[i]=b[i]=0; adam_t[r]=0; }
static void forget(); static void again();
static void tabinit(int r){ for(int i=0;i<NTB;i++) TP[r][i]=TA[r][i]=TV[r][i]=0; if(r==0){ for(int i=0;i<NCNT;i++) CNT[i]=0; forget(); again(); } }
static void adam(int r,float scale){ float*p=(float*)&net[r],*g=(float*)&gnet,*m=(float*)&adam_m[r],*v=(float*)&adam_v[r]; adam_t[r]++; float t=adam_t[r]; float c1=1-fexp(t*flog(0.9f)),c2=1-fexp(t*flog(0.999f)); float gn=0; for(int i=0;i<NPAR;i++) gn+=g[i]*g[i]; gn=FSQRT(gn)*scale; float cl=gn>0.7f?0.7f/gn:1; float lr=C_lr/c1;
  for(int i=0;i<NPAR;i++){ float x=g[i]*scale*cl; m[i]=0.9f*m[i]+0.1f*x; v[i]=0.999f*v[i]+0.001f*x*x; p[i]-=lr*m[i]/(FSQRT(v[i]/c2)+1e-6f); g[i]=0; } }

// ---- 하루 돌리기 ----
static World BASE, WD; static int HEAD[MB], TAIL[MB]; static int LEARN_REC=1; static int GREEDY=0;
static int GCN[MO+4]; // 간수가 살피거나 지킨 곳 세기
static int NNEW; // 오늘 처음 겪은 상황
// 죄수가 오늘 고른 일의 기록, 그리고 그 기록대로 다시 살아 보기
#define ML 240
typedef struct { u8 verb; i16 tgt; i8 item; i16 t; } Act;
static Act LOGA[NPR][ML], SCR[NPR][ML]; static int NLOG[NPR], NSCR[NPR], SPOS[NPR]; static int SCRIPT=0; static u8 SKIP[NPR][ML];
static int IDLE[NPR]; // 뺀 일 대신 그 시간만큼 가만히 있기
static int scripted(World*w,int p){ int sk=0; while(SPOS[p]<NSCR[p]&&SKIP[p][SPOS[p]]){ SPOS[p]++; sk=1; } IDLE[p]=0; if(SPOS[p]>=NSCR[p]) return 0; Act*a=&SCR[p][SPOS[p]]; if((sk||(SPOS[p]>0&&SKIP[p][SPOS[p]-1]))&&w->t<a->t){ IDLE[p]=a->t-w->t; return 0; } SPOS[p]++; for(int c=0;c<NCA;c++) if(CA[c].verb==a->verb&&CA[c].tgt==a->tgt&&CA[c].item==a->item) return c; return 0; }
static void decide(World*w,int id){
  int r=ISP(id)?0:1; if(r==0) cands_p(w,id); else cands_g(w,id); if(NCA<=0) return;
  if(r==0&&SCRIPT){ int c=scripted(w,id); if(NLOG[id]<ML){ LOGA[id][NLOG[id]++]=(Act){CA[c].verb,CA[c].tgt,CA[c].item,w->t}; } begin(w,id,&CA[c]); if(IDLE[id]&&IDLE[id]<8) w->b[id].timer=8-IDLE[id]; return; } if(ND>=MAXD-1||NCP>=MAXCP-MC){ w->over=1; return; }
  Dec*d=&D[ND]; int save=NCP; d->role=r; d->body=id; d->t=w->t; d->rew=0; d->next=-1; if(r==0) feat_p(w,id,d); else feat_g(w,id,d);
  d->val=forward(d,r); float u=rndb(&w->b[id],1<<20)/(float)(1<<20); int a=0; if(GREEDY){ float m=-1; for(int c=0;c<d->nc;c++) if(PR[c]>m){m=PR[c];a=c;} } else { for(a=0;a<d->nc-1;a++){ u-=PR[a]; if(u<=0) break; } } d->act=a; d->logp=flog(PR[a]+1e-12f);
  Cand*c=&CA[a]; if(r==0){ if(NLOG[id]<ML) LOGA[id][NLOG[id]++]=(Act){c->verb,c->tgt,c->item,w->t}; int ik=c->item>=0?w->o[c->item].k:0; int dk=(c->verb*5+(c->tgt+1)*3+ik*11)&63; if(DID[id][dk]<9) DID[id][dk]++;
    u32 vk=(d->key^(d->key>>13))&((1<<13)-1); if(!VIS[vk]){ VIS[vk]=1; u32 ck=(d->key*0x9e3779b1u)>>14; if(LEARN_REC&&CNT[ck]<65535) CNT[ck]++; if(CNT[ck]==1) NNEW++; if(TAIL[id]>=0) D[TAIL[id]].rew+=C_cur*(LOWRATE||RATE<C_comf?C_early:1)/FSQRT((float)(CNT[ck]?CNT[ck]:1)); } }
  else { if(c->verb==V_INSPECT&&c->tgt>=0) LASTI[c->tgt]=w->t; if(LEARN_REC){ if(c->verb==V_INSPECT||c->verb==V_STAND) GCN[c->tgt]++; else if(c->verb==V_CHECK) GCN[MO]++; else if(c->verb==V_NOISE) GCN[MO+1]++; } }
  if(LEARN_REC){ if(TAIL[id]>=0) D[TAIL[id]].next=ND; else HEAD[id]=ND; TAIL[id]=ND; ND++; } else NCP=save;
  begin(w,id,c); }
static void daystart(u32 seed){ WD=BASE; WD.rng=seed*2654435761u+99991; if(!WD.rng) WD.rng=1; for(int b=0;b<MB;b++){ WD.b[b].rng=hh(seed,b*77+13)|1; for(int i=0;i<4;i++) rndb(&WD.b[b],2); } for(int p=0;p<NPR;p++) NLOG[p]=SPOS[p]=0; NEV=0; for(int i=0;i<MO;i++) LASTI[i]=-200; for(int p=0;p<NPR;p++) for(int i=0;i<64;i++) DID[p][i]=0; for(int i=0;i<(1<<13);i++) VIS[i]=0; for(int b=0;b<MB;b++) HEAD[b]=TAIL[b]=-1; for(int p=0;p<NPR;p++) REWARD_P[p]=0; REWARD_ESC=0; NNEW=0; }
static void daytick(World*w){
  for(int b=0;b<FD;b++){ Body*x=&w->b[b]; if(x->on&&!x->free&&!x->busy&&!x->stun&&!(x->chase>=0)) decide(w,b); }
  step(w);
  if(REWARD_ESC){ for(int p=0;p<NPR;p++) if(REWARD_ESC>>p&1){ for(int q=0;q<NPR;q++) if(w->b[q].on&&TAIL[q]>=0) D[TAIL[q]].rew+=q==p?1:C_buddy; for(int g=FG;g<FD;g++) if(TAIL[g]>=0) D[TAIL[g]].rew-=1; } REWARD_ESC=0; }
  for(int p=0;p<NPR;p++) if(REWARD_P[p]){ for(int g=FG;g<FD;g++) if(TAIL[g]>=0) D[TAIL[g]].rew+=C_catch; REWARD_P[p]=0; } }
static void dayrun(u32 seed){ daystart(seed); while(!WD.over) daytick(&WD); }
// 방금 산 하루에서 없어도 됐던 일 가려내기: 하나씩 빼고 같은 날을 다시 살아 봅니다. 그래도 나가면 필요 없던 일입니다.
static int MINT;
static int tryday(u32 seed,int who){ daystart(seed); WD.stopat=who+1; while(!WD.over&&WD.t<MINT) daytick(&WD); return WD.b[who].free; }
static int minimize(u32 seed,int who){ int keep=LEARN_REC; LEARN_REC=0; for(int p=0;p<NPR;p++){ NSCR[p]=NLOG[p]; for(int i=0;i<NLOG[p];i++){ SCR[p][i]=LOGA[p][i]; SKIP[p][i]=0; } }
  SCRIPT=1; MINT=9999; if(!tryday(seed,who)){ SCRIPT=0; LEARN_REC=keep; return -1; } MINT=WD.t+60; int need=0;
  for(int p=0;p<NPR;p++) for(int i=SPOS[p];i<NSCR[p];i++) SKIP[p][i]=1; // 나간 뒤의 일
  int ch=1; for(int sz=64;sz>=1;sz>>=1) for(int rep=0;rep<(sz==1?6:1)&&(sz>1||rep==0||ch);rep++){ ch=0; for(int q=1;q<=NPR;q++){ int p=(who+q)%NPR; for(int e=NSCR[p];e>0;e-=sz){ u8 old[64]; int any=0,b0=e-sz<0?0:e-sz; for(int i=b0;i<e;i++){ old[i-b0]=SKIP[p][i]; if(!SKIP[p][i]) any=1; SKIP[p][i]=1; } if(any){ if(!tryday(seed,who)) for(int i=b0;i<e;i++) SKIP[p][i]=old[i-b0]; else ch=1; } } } }
  tryday(seed,who); for(int p=0;p<NPR;p++) for(int i=0;i<NSCR[p];i++) if(!SKIP[p][i]) need++; SCRIPT=0; LEARN_REC=keep; return need; }
static void gae(){ // 하루가 끝난 뒤 되짚기
  for(int b=0;b<FD;b++){ int i=HEAD[b]; if(i<0||!LEARN_REC) continue; static int st[4096]; int n=0; while(i>=0&&n<4096){ st[n++]=i; i=D[i].next; } float a=0,nv=0; int nt=WD.t; for(int k=n-1;k>=0;k--){ Dec*d=&D[st[k]]; int dt=nt-d->t; float gm=fexp(dt*flog(C_gam)); float del=d->rew+(k==n-1?0:gm*nv)-d->val; a=del+(k==n-1?0:gm*C_lam*a); d->adv=a; d->ret=a+d->val; nv=d->val; nt=d->t; } } }
// 성공한 날 되새기기: 누군가 나간 날의 선택을 스물네 날치까지 외워 두고 틈틈이 다시 봅니다
#define SLOTS 24
#define SDEC 320
#define SCF 12000
static Dec SD[SLOTS][SDEC]; static CF SC[SLOTS][SCF]; static int SN[SLOTS], SW; static float C_sil=0.4f; static int GOODS, DAYS; // 닷새에 하루쯤 나가게 되면 되새김을 그만둠

static void remember(){ DAYS++; if(WD.nesc) GOODS++; if(DAYS>=128){ RATE=GOODS/(float)DAYS; if(GOODS*5>DAYS){ LOWRATE=0; } DAYS=GOODS=0; } if(!LEARN_REC||!WD.nesc||C_sil<=0) return; int n=0,cf=0,k=SW; for(int b=0;b<NPR;b++){ int i=HEAD[b]; if(i<0) continue; static int st[4096]; int m=0; while(i>=0&&m<4096){ st[m++]=i; i=D[i].next; } int goal=-1; for(int q=m-1;q>=0;q--) if(D[st[q]].rew>=0.45f){ goal=q; break; } if(goal<0) continue; float R=0; int nt=WD.t; for(int q=goal;q>=0;q--){ Dec*d=&D[st[q]]; float r=d->rew>=0.45f?(d->rew>=0.95f?1:C_buddy):0; R=r+R*fexp((nt-d->t)*flog(C_gam)); nt=d->t; if(n>=SDEC||cf+d->nc>SCF) break; Dec*e=&SD[k][n++]; *e=*d; e->ret=R; e->co=cf; for(int c=0;c<d->nc;c++) SC[k][cf++]=CP[d->co+c]; } }
  if(n){ SN[k]=n; SW=(SW+1)%SLOTS; } }
static void again(){ LOWRATE=1; RATE=0; GOODS=DAYS=0; }
static void forget(){ for(int i=0;i<SLOTS;i++) SN[i]=0; SW=0; }
static float STAT[12];
static int ORD[MAXD];
static void learn(){
  for(int r=0;r<2;r++){ if(!(C_learnmask>>r&1)) continue; int n=0; float m=0,s=0; for(int i=0;i<ND;i++) if(D[i].role==r){ ORD[n++]=i; m+=D[i].adv; } if(n<32) continue; m/=n; for(int i=0;i<n;i++){ float x=D[ORD[i]].adv-m; s+=x*x; } s=FSQRT(s/n)+1e-4f; if(s<0.02f) s=0.02f; float ent=0,kl=0,vl=0; int cnt=0;
    for(int e=0;e<C_epochs;e++){ for(int i=n-1;i>0;i--){ int j=r32()%(i+1); int t=ORD[i];ORD[i]=ORD[j];ORD[j]=t; } int inb=0;
      for(int i=0;i<n;i++){ Dec*d=&D[ORD[i]]; float V=forward(d,r); float lp=flog(PR[d->act]+1e-12f); float ratio=fexp(lp-d->logp); float A=(d->adv-m)/s; if(A>6)A=6; if(A<-6)A=-6; int clip=(A>0&&ratio>1+C_clip)||(A<0&&ratio<1-C_clip); float Hh=0; for(int c=0;c<d->nc;c++) Hh-=PR[c]*flog(PR[c]+1e-12f);
        float dl[MC]; for(int c=0;c<d->nc;c++){ float g=0; if(!clip) g+=A*ratio*(PR[c]-(c==d->act)); g+=C_ent[r]*PR[c]*(flog(PR[c]+1e-12f)+Hh); dl[c]=WARM[r]>0?0:g; } float ve=V-d->ret; if(ve>1)ve=1; if(ve<-1)ve=-1; backward(d,r,dl,0.5f*ve); ent+=Hh; kl+=d->logp-lp; vl+=ve*ve; cnt++;
        if(++inb==C_mb||i==n-1){ if(C_net) adam(r,1.0f/inb); inb=0; } } }
    if(r==0&&C_sil>0&&LOWRATE){ int inb=0; for(int k=0;k<SLOTS;k++) for(int i=0;i<SN[k];i++){ Dec*d=&SD[k][i]; static CF tmp[MC]; int co=d->co; if(NCP+d->nc>=MAXCP) break; for(int c=0;c<d->nc;c++) CP[NCP+c]=SC[k][co+c]; Dec e2=*d; e2.co=NCP; float V=forward(&e2,0); float A=d->ret-V; if(A<=0.02f) continue; float dl[MC]; float g=C_sil*(A/s>4?4:A/s); for(int c=0;c<d->nc;c++) dl[c]=g*(PR[c]-(c==d->act)); if(A>1)A=1; backward(&e2,0,dl,-0.25f*A); if(++inb==C_mb){ if(C_net) adam(0,1.0f/inb); inb=0; } } if(inb&&C_net) adam(0,1.0f/C_mb); }
    if(WARM[r]>0) WARM[r]--; STAT[r*4]=ent/cnt; STAT[r*4+1]=kl/cnt; STAT[r*4+2]=vl/cnt; STAT[r*4+3]=n; }
  ND=0; NCP=0; }
