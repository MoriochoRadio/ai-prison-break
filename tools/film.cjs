// 훈련한 뒤 새 작전이 나올 때마다 이야기로 풀어 보기
const PB=require('./load.cjs'); const a=Object.fromEntries(process.argv.slice(2).map(s=>s.split('='))); const j=new PB.Jail(); const m=PB.parse(PB_MAPS.find(x=>x.id===(a.map||'crumb')));
const names=k=>Object.entries(PB.M).filter(([n,b])=>k&b).map(([n])=>n).join('+')||'WALK';
j.x.b_seed(+(a.seed||1)); j.load(m,1); j.x.b_init(0); j.x.b_init(1); j.set({learn:+(a.learn||3)}); if(a.cur) j.set({cur:+a.cur});
const seen={}; let day=0,shown=0; for(;day<+(a.days||6000);){ for(let i=0;i<64;i++){ const sd=day*7+3; const n=j.x.d_run(sd); day++; if(n) for(let p=0;p<3;p++){ if(!j.x.d_mask(p)) continue; const orig=j.x.d_mask(p); const need=j.x.d_min(sd,p); const k=j.x.d_mask(p),g=j.x.d_gate(p); const id=g+':'+k; if(need<0){ console.log('!! 되풀이 실패',day); continue; } if(!seen[id]){ seen[id]=1; if(day>+(a.from||0)&&shown++<+(a.show||4)){ const ev=j.events(); console.log('\n### '+day+'일째',PB.GATE[g],names(k),'| 원래',names(orig),'| 필요한 일',need,'/',j.x.d_nlog(0)+j.x.d_nlog(1)+j.x.d_nlog(2)); 
  j.set({rec:0}); j.x.d_script(1); j.x.d_start(sd,1); while(!j.x.d_tick()&&!j.body(p).free); j.x.d_script(0); j.set({rec:1}); for(const s of PB_STORY.tell(j,j.events())) console.log('  ',PB_STORY.clock(s.t).padEnd(8),s.who>=0?(s.who<3?'죄수'+(s.who+1):s.who<7?'간수'+(s.who-2):'개'):'',s.text); } } j.x.d_run; } }
  j.x.d_learn(); }
console.log(Object.keys(seen).length,'가지');
