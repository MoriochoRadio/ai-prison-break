// 연습장. 화면 뒤(웹 워커)에서 하루를 수없이 되풀이하며 죄수와 간수를 번갈아 가르칩니다.
PB_PART(function(G){
const PB=G.PB,{K,M,V,N}=PB,S=()=>G.PB_STORY;
const GN=['걸어 나가기','벽 구멍','울타리','열쇠','간수복','꽁무니 따라가기','화재 경보','괴어 둔 문','세탁 카트','친구가 민 카트'];
const TITLE=['그냥 걸어 나가기','벽 뚫고 나가기','울타리 넘기','열쇠 빼돌리기','펭귄인 척하기','꽁무니 따라가기','가짜 불이야','문 괴어 두기','빨래가 되어 나가기','친구가 미는 빨래'];
const AID=[[M.VENT,'환풍구 타고'],[M.DUMMY,'이불 대역 쓰고'],[M.FUSE,'불 끄고'],[M.COVER,'카메라 가리고'],[M.COOKIE,'쿠키로 꼬드기고'],[M.SOAP,'비누 깔고'],[M.UNIFORM,'간수복 입고'],[M.KEY,'열쇠 챙기고'],[M.WEDGE,'문 괴고'],[M.TAIL,'꽁무니 밟고'],[M.ALARM,'경보 울리고'],[M.HOLE,'벽 뚫고'],[M.FENCE,'울타리 넘고'],[M.BUDDY,'둘이서']];
const OWN=[0,M.HOLE,M.FENCE,M.KEY,M.UNIFORM,M.TAIL,M.ALARM,M.WEDGE,M.CART,M.CART|M.PUSHED|M.BUDDY];
const aids=(g,m)=>AID.filter(a=>m&a[0]&&!(OWN[g]&a[0])).map(a=>a[1]);
const title=(g,m)=>{ const a=aids(g,m).slice(0,2); return (a.length?a.join(', ')+', ':'')+TITLE[g]; };
const pop=x=>{ let n=0; while(x){ n+=x&1; x>>>=1; } return n; };
class Lab{
  constructor(post){ this.j=new PB.Jail(); this.post=post||(()=>{}); this.on=false; }
  load(o){ const j=this.j; this.map=o.map; this.seed=o.seed||1; j.x.b_seed(this.seed); j.load(o.map,1); if(!o.keep||!this.ready){ j.x.b_init(0); j.x.b_init(1); } else { j.x.b_tab(0); j.x.b_tab(1); } this.ready=true; this.np=o.map.bodies.filter(b=>b[0]<3).length; this.day=0; this.esc=0; this.nextday=0; this.phase='P'; this.pd=0; this.win=[]; this.round=1; this.rounds=[]; this.sig={}; this.min={}; this.films=0; this.first=0; this.gate={}; this.cnt=new Array(10).fill(0); this.caught=0; this.gens={P:[],G:[]}; j.x.g_clr(); j.x.d_drop(); this.gens.P.push(j.snap(0)); this.gens.G.push(j.snap(1)); this.where=S().rooms(j); const news=this.measure(200); this.zero=news; return {np:this.np,newborn:news}; }
  // 배우지 않고 며칠 살아 보기
  measure(n,base){ const j=this.j; j.set({rec:0}); let e=0; const c=new Array(10).fill(0); for(let i=0;i<n;i++){ j.x.d_run((base||770000000)+i*13+this.day); let any=0; for(let p=0;p<3;p++) if(j.x.d_mask(p)){ any=1; c[j.x.d_gate(p)]++; } e+=any; } j.x.d_drop(); j.set({rec:1}); return {rate:e/n,by:c.map(v=>v/n)}; }
  spot(i){ const o=this.map.objs[i]; if(i===64) return '지나가는 사람 몸수색'; if(i===65) return '소리 난 곳 가 보기'; const q=this.j.obj(i),at=q.home>=0?q.home:q.at; const r=this.where(at),n=S().NAME[q.k]; return (r&&r!=='문간'&&r!==n?r+' ':'')+n; }
  guards(days){ const p=this.j.x.g_cnt()>>2,a=Array.from(this.j.i32.subarray(p,p+66)); this.j.x.g_clr(); return a.map(v=>v/Math.max(1,days)); }
  film(sd,who,day,gate){ // 새 작전이면 군더더기를 덜어 내고 필름으로
    const j=this.j,x=j.x; const need=x.d_min(sd,who); if(need<0) return null; const m=x.d_mask(who),g=x.d_gate(who),key=g+':'+m; let total=0,p; for(p=0;p<3;p++) total+=x.d_nlog(p); const tt=x.d_t(); if(this.min[key]){ this.min[key].n++; return null; } this.min[key]={n:1,day};
    const kinds={}; for(p=0;p<3;p++){ const s=x.d_skip(p); for(let i=0;i<x.d_nlog(p);i++) if(!j.u8[s+i]){ for(const f of [1,2]){ const t=x.d_log(p,i,f); if(t>=0&&t<100) kinds[j.obj(t).k]=1; else if(t>=100) kinds['b'+(t>=107?'d':'p')]=1; } } }
    j.set({rec:0}); const run=()=>{ x.d_script(1); x.d_start(sd,1); const tr=G.PB_TRACE.rec(j,()=>j.body(who).free); x.d_script(0); return {tr,steps:S().tell(j,j.events())}; }; const a=run(); x.d_unskip(); const b=run(); j.set({rec:1}); x.d_drop&&0;
    const nk=Object.keys(kinds).filter(k=>+k!==K.FENCE&&+k!==K.DOOR).length,ns=pop(m&~(M.WALK)); const score=ns*10+nk*5;
    return {key,gate:g,mask:m,title:title(g,m),day,who,need,total,time:a.tr.n-1,origTime:b.tr.n-1,tr:a.tr,steps:a.steps,orig:b.tr,origSteps:b.steps,score,tricks:ns,kinds:nk,round:this.round,mapId:this.map.id,mapName:this.map.name}; }
  batch(){ const j=this.j,x=j.x; const P=this.phase==='P'; j.set({learn:P?1:2}); let made=0; const n=64; for(let i=0;i<n;i++){ const sd=(this.seed*1000003+this.day*7)|0; const e=x.d_run(sd); this.day++; this.pd++; this.caught+=x.w_caught(0); const w=e>0; this.win.push(w); if(this.win.length>400) this.win.shift(); if(!w) continue; this.esc++; if(!this.first){ this.first=this.day; this.post({t:'first',day:this.day}); }
      let who=-1,fresh=null; for(let p=0;p<3;p++){ const m=x.d_mask(p); if(!m) continue; const g=x.d_gate(p); this.cnt[g]++; if(!this.gate[g]){ this.gate[g]=this.day; this.post({t:'gate',g,name:GN[g],day:this.day}); } const k=g+':'+m; if(!this.sig[k]) fresh=[k,p]; this.sig[k]=(this.sig[k]||0)+1; }
      if(fresh&&made<2){ made++; const f=this.film(sd,fresh[1],this.day); if(f) this.post({t:'film',film:f}); } else if(fresh) delete this.sig[fresh[0]]; }
    x.d_learn(); }
  rate(){ if(!this.win) return 0; let s=0; for(const v of this.win) s+=v; if(this.win.length>=64) return s/this.win.length; const r=this.rounds&&this.rounds[this.rounds.length-1]; return r?r.rate:this.win.length?s/this.win.length:0; } // 차례가 막 바뀌면 방금 잰 값으로
  turn(force){ // 차례 넘기기
    const r=this.rate(),P=this.phase==='P',d=this.pd; if(!force){ if(d<1500) return false; if(P&&(this.first===0||(r<.6&&d<(r<.05?14000:5000)))) return false; if(!P&&r>.12&&d<4000) return false; }
    const m=this.measure(200),g=this.guards(d); const top=g.map((v,i)=>[i,v]).filter(q=>q[1]>0); const row={round:this.round,phase:this.phase,day:this.day,days:d,rate:m.rate,by:m.by,guard:g}; const prev=this.lastG; if(!P){ this.lastG=g; const base=prev||this.g0||g; row.shift=top.map(q=>({name:this.spot(q[0]),from:base[q[0]],to:q[1]})).sort((a,b)=>(b.to-b.from)-(a.to-a.from)).slice(0,3); } else if(!this.g0) this.g0=g;
    this.rounds.push(row); const s=this.j.snap(P?0:1),L=this.gens[this.phase]; L.push(s); if(L.length>13) L.splice(1,1); if(!P){ this.round++; this.j.x.b_forget(); } this.phase=P?'G':'P'; this.j.x.b_turn(P?1:0); this.pd=0; this.win=[]; this.post({t:'turn',row,phase:this.phase,round:this.round,gens:[this.gens.P.length,this.gens.G.length]}); return true; }
  stats(){ if(!this.win) return {t:'stat',day:0,esc:0,rate:0,phase:'P',pd:0,round:1,cnt:[],kinds:0,first:0}; return {t:'stat',day:this.day,esc:this.esc,rate:this.rate(),phase:this.phase,pd:this.pd,round:this.round,cnt:this.cnt.slice(),kinds:Object.keys(this.min).length,first:this.first}; }
  today(){ const j=this.j; j.set({rec:0}); const sd=(Math.random()*1e9)|0; j.x.d_start(sd,1); const tr=G.PB_TRACE.rec(j); const steps=S().tell(j,j.events()); const free=[0,1,2].map(p=>j.x.d_mask(p)?j.x.d_gate(p):-1); j.set({rec:1}); return {t:'today',tr,steps,free,day:this.day,gate:free.map(g=>g<0?'':GN[g])}; }
  match(){ // 옛 죄수와 새 간수, 모두 붙여 보기
    const j=this.j,cp=j.snap(0),cg=j.snap(1),R=[]; const P=this.gens.P,Q=this.gens.G; const t0=Date.now(); this.measure(20); const ms=(Date.now()-t0)/20,days=Math.max(20,Math.min(80,Math.floor(20000/(P.length*Q.length*Math.max(.05,ms))))); // 느린 기기에서는 덜 돌려 20초쯤에 끝냄
    for(let a=0;a<P.length;a++){ j.unsnap(0,P[a]); const r=[]; for(let b=0;b<Q.length;b++){ j.unsnap(1,Q[b]); r.push(this.measure(days,660000000+a*1e5+b*1e4).rate); } R.push(r); this.post({t:'matchrow',a,row:r,n:P.length,m:Q.length}); } j.unsnap(0,cp); j.unsnap(1,cg); return R; }
  check(map){ const k=this.chk||(this.chk=new PB.Jail()); k.load(map,1); const rel=k.x.q_relaxed(); if(!rel) return {t:'check',ok:0}; const s=k.x.q_solve(); const steps=[]; k.x.d_start(1,0); if(s===1) for(let i=0;i<k.x.q_n();i++){ const g=k.x.q_act(i,1),it=k.x.q_act(i,2); steps.push({who:k.x.q_act(i,3),v:V[k.x.q_act(i,0)],k:g>=100?0:g>=0?k.obj(g).k:0,b:g>=100?g-100:-1,it:it>=0?k.obj(it).k:0}); } const guard=map.bodies.some(b=>b[0]>2&&b[0]<7); return {t:'check',ok:s===1?2:1,open:s===1&&steps.length===1&&steps[0].v==='OUT',sure:s!==-1,guard,steps}; }
}
const say=s=>{ const N=S().NAME,J=S().J,t=N[s.k]||'',i=N[s.it]||''; const w=s.who?S().WHO[s.who]+': ':''; return w+({OUT:'바깥으로 걸어 나가기',TAKE:J(t,'을')+' 챙기기',ENTER:J(t,'으로').replace(/으?로$/,'')+(s.k===K.VENT?'로 들어가기':'에 숨기'),PRESS:J(t,'을')+' 누르기',CLIMB:'울타리 넘기',DIG:s.k===K.BRICK?'숟가락으로 벽 파기':'숟가락으로 환풍구 열기',COVER:t+'에 '+J(i,'을')+' 덮기',GIVE:S().WHO[s.b]+'에게 '+J(i||'','을')+' 던져 주기',PLACE:t+' 앞에 '+J(i,'을')+' 놓기',CRAWL:'다른 환풍구로 나오기',WEAR:'간수복 입기',GOTO:'울타리 앞에 서서 받쳐 줄 준비 하기',LEAVE:'밖으로 나오기'}[s.v]||s.v); };
G.PB_LAB={Lab,GN,TITLE,title,aids,say};
if(typeof G.document==='undefined'&&typeof G.postMessage==='function'&&typeof G.importScripts!=='undefined'||G.PB_FORCE_WORKER){
  const L=new Lab(m=>{ const tf=[]; if(m.film) tf.push(m.film.tr.data.buffer,m.film.orig.data.buffer); G.postMessage(m,tf); }); let on=false,last=0,busy=false,pace=0,due=0; const next=f=>setTimeout(f,0);
  function loop(){ busy=false; if(!on) return; const t0=Date.now(); let n=0; while(Date.now()-t0<60){ if(pace&&Date.now()<due) break; const d0=L.day; L.batch(); n++; if(pace) due=Math.max(Date.now()-200,due)+(L.day-d0)*1000/pace; if(L.turn()) break; } if(Date.now()-last>200){ last=Date.now(); G.postMessage(L.stats()); } go(); }
  function go(){ if(!busy&&on){ busy=true; const w=pace?due-Date.now():0; if(w>4) setTimeout(loop,Math.min(w,300)); else next(loop); } }
  G.onmessage=e=>{ const m=e.data; try{ if(m.c==='load'){ const r=L.load(m); G.postMessage(Object.assign({t:'loaded',id:m.map.id},r)); } else if(m.c==='go'){ on=true; go(); } else if(m.c==='pace'){ pace=m.v; due=0; } else if(m.c==='stop'){ on=false; G.postMessage(L.stats()); } else if(m.c==='today'){ const r=L.today(); r.tag=m.tag; G.postMessage(r,[r.tr.data.buffer]); } else if(m.c==='turn'){ L.turn(true); G.postMessage(L.stats()); } else if(m.c==='match'){ on=false; G.postMessage({t:'match',R:L.match()}); } else if(m.c==='check'){ const r=L.check(m.map); r.tag=m.tag; G.postMessage(r); } }catch(err){ G.postMessage({t:'error',m:String(err&&err.stack||err)}); } };
}
});
