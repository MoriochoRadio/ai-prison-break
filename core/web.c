// 브라우저와 node가 부르는 함수들
#include "check.h"
#define EX __attribute__((visibility("default")))
EX void j_clear(int T,int rolls,int c0,int cper,int id){ w_clear(&BASE); BASE.T=T; BASE.rolls=rolls; BASE.cart0=c0; BASE.cartper=cper; PRISON=hh(0x1234567,id); }
EX void j_terr(int i,int t){ BASE.terr[i]=t; }
EX int j_obj(int k,int at,int param){ return w_obj(&BASE,k,at,param); }
EX void j_body(int id,int at){ w_body(&BASE,id,at); }
EX void j_finish(){ w_finish(&BASE); }
EX void b_seed(int s){ RS=s*2654435761u+1; if(!RS) RS=5; }
EX void b_init(int r){ netinit(r); tabinit(r); }
EX void b_tab(int r){ tabinit(r); }
EX void b_forget(){ forget(); } EX void b_turn(int r){ WARM[r]=C_warm; }
EX float* b_net(int r){ return (float*)&net[r]; }
EX float* b_tp(int r){ return TP[r]; } EX float* b_tv(int r){ return TV[r]; }
EX int b_npar(){ return NPAR; }
EX void c_set(int i,float v){ switch(i){case 0:C_lr=v;break;case 1:C_tlr=v;break;case 2:C_ent[0]=v;break;case 3:C_ent[1]=v;break;case 4:C_gam=v;break;case 5:C_lam=v;break;case 6:C_clip=v;break;case 7:C_cur=v;break;case 8:C_buddy=v;break;case 9:C_catch=v;break;case 10:C_table=v;break;case 11:C_epochs=v;break;case 12:C_mb=v;break;case 13:C_learnmask=v;break;case 14:GREEDY=v;break;case 15:LEARN_REC=v;break;case 16:C_net=v;break;case 17:C_sil=v;break;case 18:C_early=v;break;case 19:C_warm=v;break;case 20:C_comf=v;break;} }
EX int d_run(int seed){ dayrun(seed); gae(); remember(); return WD.nesc; }
EX void d_start(int seed,int rec){ daystart(seed); WD.rec=rec; }
EX int d_tick(){ if(!WD.over) daytick(&WD); return WD.over; }
EX void d_learn(){ learn(); }
EX void d_drop(){ ND=0; NCP=0; }
EX int d_nd(){ return ND; } EX int d_t(){ return WD.t; } EX int d_new(){ return NNEW; }
EX int d_mask(int p){ return WD.b[p].free?WD.b[p].mask:0; }
EX int d_min(int seed,int who){ return minimize(seed,who); }
EX u8* d_skip(int p){ return SKIP[p]; } EX int d_nlog(int p){ return NSCR[p]; }
EX void d_script(int on){ SCRIPT=on; }
EX int d_gate(int p){ return WD.b[p].gate; }
EX int* g_cnt(){ return GCN; } EX void g_clr(){ for(int i=0;i<MO+4;i++) GCN[i]=0; }
EX void d_unskip(){ for(int p=0;p<NPR;p++) for(int i=0;i<ML;i++) SKIP[p][i]=0; }
EX int d_log(int p,int i,int f){ Act*a=&SCR[p][i]; return f==0?a->verb:f==1?a->tgt:f==2?a->item:a->t; }
EX int e_n(){ return NEV; } EX Ev* e_ptr(){ return EV; }
EX World* w_ptr(){ return &WD; } EX World* w_base(){ return &BASE; }
EX float* s_ptr(){ return STAT; }
#define OFS(f) __builtin_offsetof(World,f)
#define OFB(f) __builtin_offsetof(Body,f)
#define OFO(f) __builtin_offsetof(Obj,f)
EX int w_info(int i){ int a[]={sizeof(World),sizeof(Body),sizeof(Obj),OFS(terr),OFS(o),OFS(b),OFS(dark),OFS(no),sizeof(Ev),OFS(fire),OFS(cartst),OFB(at),OFB(hold),OFB(worn),OFB(in),OFB(on),OFB(dir),OFB(free),OFB(stun),OFB(caught),OFB(wanted),OFB(verb),OFB(phase),OFB(tgt),OFB(item),OFB(illegal),OFB(chase),OFB(note),OFB(nk),OFB(nage),OFB(vent),OFB(friendly),OFO(k),OFO(st),OFO(known),OFO(param),OFO(at),OFO(home),OFO(hp),OFO(by),OFO(occ)}; return i<(int)(sizeof(a)/4)?a[i]:-1; }
EX int sn_size(){ return (int)(sizeof(Net)+sizeof(TP[0])+sizeof(TV[0])); }
// 두뇌 통째로 꺼내기, 넣기 (옛 죄수와 새 간수를 붙여 볼 때)
static float SNB[(sizeof(Net)+sizeof(float)*NTB*2)/4];
EX float* sn_get(int r){ __builtin_memcpy(SNB,&net[r],sizeof(Net)); __builtin_memcpy(SNB+NPAR,TP[r],sizeof(TP[r])); __builtin_memcpy(SNB+NPAR+NTB,TV[r],sizeof(TV[r])); return SNB; }
EX void sn_set(int r){ __builtin_memcpy(&net[r],SNB,sizeof(Net)); __builtin_memcpy(TP[r],SNB+NPAR,sizeof(TP[r])); __builtin_memcpy(TV[r],SNB+NPAR+NTB,sizeof(TV[r])); }
EX int q_relaxed(){ return relaxed(&BASE); } EX int q_solve(){ return solve(); } EX int q_n(){ return NSOL; } EX int q_act(int i,int f){ return f==0?SOL[i].verb:f==1?SOL[i].tgt:f==2?SOL[i].item:f==3?SOLW[i]:SOL[i].t; }
EX u8* w_room(){ return ROOM; }
EX int w_caught(int p){ return WD.b[p].caught; }
