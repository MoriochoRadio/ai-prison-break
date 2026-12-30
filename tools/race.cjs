// 죄수와 간수가 번갈아 배우기. 회차마다 두뇌를 떠 두었다가 옛 죄수와 새 간수를 붙여 봅니다.
const PB=require('./load.cjs'); const a=Object.fromEntries(process.argv.slice(2).map(s=>s.split('='))); const j=new PB.Jail(); const m=PB.parse(PB_MAPS.find(x=>x.id===(a.map||'crumb'))); const seed=+(a.seed||1);
j.x.b_seed(seed); j.load(m,1); j.x.b_init(0); j.x.b_init(1); for(const k of ['lr','tlr','entP','entG','cur','gam','catch_','net','table','epochs','buddy']) if(a[k]!==undefined) j.set({[k]:+a[k]});
const R=+(a.rounds||8), DP=+(a.dp||3000), DG=+(a.dg||3000), B=+(a.batch||64); let day=seed*1e6; const P=[],Gs=[]; const t0=Date.now(); const np=m.bodies.filter(b=>b[0]<3).length;
function play(n){ j.set({rec:0}); let e=0,c={}; for(let i=0;i<n;i++){ j.x.d_run(77e6+i*13+day%997); let any=0; for(let p=0;p<3;p++){ if(j.x.d_mask(p)){ any=1; const g=PB.GATE[j.x.d_gate(p)]; c[g]=(c[g]||0)+1; } } e+=any; } j.x.d_drop(); j.set({rec:1}); return [e/n,Object.entries(c).sort((x,y)=>y[1]-x[1]).slice(0,4).map(([k,v])=>k+' '+(v/n*100|0)+'%').join(', ')]; }
function train(mask,n){ j.set({learn:mask}); for(let i=0;i<n;){ for(let k=0;k<B;k++,i++) j.x.d_run(day++); j.x.d_learn(); } }
P.push(j.snap(0)); Gs.push(j.snap(1)); console.log('갓 태어남',play(500).join(' | '));
for(let r=1;r<=R;r++){ train(a.both?3:1,DP); const x=play(400); P.push(j.snap(0)); train(a.both?3:2,DG); const y=play(400); Gs.push(j.snap(1)); console.log(r+'회 죄수 연습 뒤',x.join(' | '),'→ 간수 연습 뒤',y.join(' | '),((Date.now()-t0)/1000|0)+'s'); }
if(!a.nocross){ console.log('가로: 간수 회차, 세로: 죄수 회차 (탈옥이 있던 날 %)'); console.log('     '+Gs.map((_,i)=>String(i).padStart(4)).join('')); for(let i=0;i<P.length;i++){ j.unsnap(0,P[i]); console.log(String(i).padStart(4),Gs.map(g=>{ j.unsnap(1,g); return String(play(200)[0]*100|0).padStart(4); }).join('')); } }
