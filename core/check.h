// 이 감옥에 나갈 길이 있나?
// 1) 넉넉한 계산: 닿을 수 있는 물건은 다 가졌다 치고, 문은 간수나 카트를 따라 다 지날 수 있다 치고도 못 나가면 길이 없는 게 확실합니다.
// 2) 실제로 해 보기: 간수와 개를 치운 감옥에서 할 수 있는 일을 하나씩 다 해 보며 가장 짧은 길을 찾습니다.
#pragma once
#include "brain.h"
static u8 RCH[N];
static int relaxed(World*b){ int gu=0,np=0,boost=0,spoon=0,key=0,uni=0,alarm=0,cart=b->cart_o>=0; for(int i=0;i<N;i++) RCH[i]=0; for(int p=0;p<NPR;p++) if(b->b[p].on){ RCH[b->b[p].at]=1; np++; } for(int g=FG;g<FD;g++) if(b->b[g].on) gu=1; int vent[16]={0};
  for(int ch=1;ch;){ ch=0;
    for(int i=0;i<N;i++) if(RCH[i]){ if(b->terr[i]==OUT) return 1; for(int d=0;d<4;d++){ int n=nb(i,d); if(n<0||RCH[n]) continue; int t=b->terr[n],ok=0; if(isfloor(t)){ int dr=b->dmap[n]; ok=1; if(dr){ int k=b->o[dr-1].k; ok=k==K_DOOR||gu||cart||(k==K_LOCK?key:(uni||alarm)); } } else if(t==BRICKW) ok=spoon; else if(t==FENCEW) ok=boost||np>1; if(ok){ RCH[n]=1; ch=1; } } }
    for(int i=0;i<b->no;i++){ Obj*o=&b->o[i]; int k=o->k; if(k==K_NONE) continue; int near=0; if(o->by>=0) near=1; else for(int d=-1;d<4&&!near;d++){ int n=d<0?o->at:nb(o->at,d); if(n<0) continue; if(RCH[n]) near=1; else if(b->terr[n]==BARS||b->terr[n]==FENCEW){ int m=nb(n,d<0?0:d); if(m>=0&&RCH[m]) near=1; } }
      if(!near) continue; if(k==K_SPOON&&!spoon) spoon=ch=1; if(k==K_KEY&&!key) key=ch=1; if(k==K_UNIFORM&&!uni) uni=ch=1; if(k==K_ALARM&&!alarm) alarm=ch=1; if((PROP[k]&P_STEP)&&!boost) boost=ch=1; if(k==K_CART){ int c=b->bmap[o->at]; b->bmap[o->at]=0; flood(b,99,o->at); b->bmap[o->at]=c; for(int j=0;j<N;j++) if(b->terr[j]==OUT&&DIST[j]<250) return 1; }
      if(k==K_VENT&&(spoon||vent[o->param&15])){ if(!vent[o->param&15]){ vent[o->param&15]=1; ch=1; } } }
    for(int i=0;i<b->no;i++){ Obj*o=&b->o[i]; if(o->k==K_VENT&&vent[o->param&15]&&!RCH[o->at]){ RCH[o->at]=1; ch=1; } } }
  return 0; }
#define NQ 2600
static World SQ[NQ]; static int SPAR[NQ]; static Act SACT[NQ]; static u8 SWHO[NQ]; static u32 SH[1<<14]; static Act SOL[64]; static u8 SOLW[64]; static int NSOL, SFULL;
static u32 wkey(World*w){ u32 h=1; for(int p=0;p<NPR;p++) if(w->b[p].on) h=hh(h,sitkey(w,p)); for(int i=0;i<w->no;i++){ Obj*o=&w->o[i]; if((PROP[o->k]&P_CARRY)&&!(PROP[o->k]&P_BULKY)&&o->by<0) h=hh(h,i*600+(o->at<0?599:o->at)); if((PROP[o->k]&P_DOOR)&&o->k!=K_DOOR&&wedged(w,o->at)) h=hh(h,9000+i); } h=hh(h,w->dark); int np=0; for(int p=0;p<NPR;p++) np+=w->b[p].on; if(np>1) for(int p=0;p<NPR;p++) if(w->b[p].on) for(int i=0;i<w->no;i++) if(w->o[i].k==K_FENCE&&cheb(w->b[p].at,w->o[i].at)<=1) h=hh(h,p*100+i+77777); return h; }
static int solve(){ // 1: 찾음, 0: 다 해 봤는데 없음, -1: 너무 많아서 모름
  NSOL=0; SFULL=0; for(int i=0;i<(1<<14);i++) SH[i]=0; int h=0,e=0; World*r=&SQ[0]; *r=BASE; for(int b=FG;b<MB;b++) r->b[b].on=0; for(int i=0;i<r->no;i++) if(r->o[i].k==K_CAM) r->o[i].st=1; for(int i=0;i<r->no;i++) if(r->o[i].by>=0){ r->o[i].by=-1; r->o[i].k=K_NONE; }
  r->T=30000; r->rolls=0; r->rec=0; int keep=NEV; SPAR[0]=-1; e=1; static World T1; int found=-1;
  while(h<e&&found<0){ World*w=&SQ[h]; for(int p=0;p<NPR&&found<0;p++){ if(!w->b[p].on||w->b[p].free) continue; cands_p(w,p); static Cand C2[MC]; int n=NCA; for(int i=0;i<n;i++) C2[i]=CA[i];
      for(int i=0;i<n&&found<0;i++){ Cand*c=&C2[i]; if(c->verb==V_WAIT||c->verb==V_WAITL||(c->verb==V_GOTO&&w->o[c->tgt].k!=K_FENCE)) continue; if(c->verb==V_GIVE&&c->tgt>=100&&ISD(c->tgt-100)) continue; if(c->verb==V_PLACE){ int k=T1.no?0:0; k=w->o[c->item].k; if(!(PROP[k]&P_BULKY)) continue; } 
        T1=*w; NEV=0; for(int q=0;q<NPR;q++) if(T1.b[q].on&&!T1.b[q].free){ T1.b[q].idle=1; T1.b[q].busy=0; T1.b[q].stun=0; }
        cands_p(&T1,p); begin(&T1,p,&CA[i]); int lim=c->verb==V_ENTER&&w->o[c->tgt].k==K_CART?500:c->verb==V_DIG?60:220; int t=0; for(;t<lim;t++){ step(&T1); if(T1.b[p].free) break; if(!T1.b[p].busy&&!T1.b[p].stun){ if(c->verb==V_DIG&&T1.o[c->tgt].hp>0&&T1.b[p].at==CA[0].stand+0) {} if(!(c->verb==V_ENTER&&w->o[c->tgt].k==K_CART)) break; } }
        while(c->verb==V_DIG&&!T1.b[p].free&&T1.o[c->tgt].hp>0&&t<400){ cands_p(&T1,p); int f=-1; for(int k=0;k<NCA;k++) if(CA[k].verb==V_DIG&&CA[k].tgt==c->tgt) f=k; if(f<0) break; begin(&T1,p,&CA[f]); while(T1.b[p].busy&&t++<400) step(&T1); }
        if(e>=NQ){ SFULL=1; if(!T1.b[p].free) continue; e=NQ-1; } u32 k=wkey(&T1); int fr=T1.b[p].free; if(!fr){ u32 x=(k|1)&((1<<14)-1); int dup=0,g=0; while(SH[x]&&g++<4000){ if(SH[x]==(k|1)){dup=1;break;} x=(x+1)&((1<<14)-1); } if(dup) continue; SH[x]=k|1; }
        SQ[e]=T1; SPAR[e]=h; SACT[e]=(Act){c->verb,c->tgt,c->item,(i16)T1.t}; SWHO[e]=p; if(fr) found=e; e++; } } h++; }
  NEV=keep; if(found<0) return SFULL?-1:0; int s[64],n=0; for(int x=found;x>0&&n<64;x=SPAR[x]) s[n++]=x; for(int i=n-1;i>=0;i--){ SOL[NSOL]=SACT[s[i]]; SOLW[NSOL++]=SWHO[s[i]]; } return 1; }
