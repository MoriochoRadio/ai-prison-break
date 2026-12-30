// C로 짠 감옥을 자바스크립트에서 쓰기 쉽게 감싼 것. 페이지, 워커, node가 함께 씁니다.
(function(G){
const W=28,H=18,N=W*H;
const T={OUT:0,WALL:1,BRICK:2,BARS:3,FENCE:4,FLOOR:5,STAFF:6,YARD:7,HOLE:8};
const K={KEY:1,SPOON:2,UNIFORM:3,SHEET:4,COOKIE:5,RADIO:6,SOAP:7,CRATE:8,CART:9,BIN:10,VENT:11,CAM:12,FUSE:13,ALARM:14,BED:15,DOOR:16,LOCK:17,EDOOR:18,BRICK:19,FENCE:20};
const V=['WAIT','WAITL','LEAVE','WEAR','OUT','GOTO','TAKE','ENTER','PRESS','CLIMB','DIG','COVER','GIVE','PLACE','CRAWL','STAND','INSPECT','CHECK','NOISE'];
const E=['NONE','TAKE','STEAL','ENTER','LEAVE','CRAWL','WEAR','DUG','UNSCREW','COVER','DUMMY','GIVE','PLACE','ALARM','FUSE','CLIMB','TAIL','KEYDOOR','EDOOR','ALARMDOOR','CATCH','ESCAPE','NOTICE','LOST','EAT','LICK','SLIP','LURED','INSPECT','FOUND','REPAIR','LIGHTS','MISSING','ROLL','FOOLED','FRISK','CARTGO','CARTBACK','STOP','WANTED','HOLE','PUSH','DECIDE'];
const M={HOLE:1,FENCE:2,VENT:4,KEY:8,UNIFORM:16,TAIL:32,ALARM:64,CART:128,PUSHED:256,FUSE:512,COOKIE:1024,RADIO:2048,COVER:4096,DUMMY:8192,SOAP:16384,BUDDY:32768,WEDGE:65536,WALK:131072};
const GATE=['걸어서','벽 구멍','울타리','열쇠','간수복','뒤따라 나감','화재 경보','문 괴기','세탁 카트','친구가 민 카트'];
const SET={lr:0,tlr:1,entP:2,entG:3,gam:4,lam:5,clip:6,cur:7,buddy:8,catch_:9,table:10,epochs:11,mb:12,learn:13,greedy:14,rec:15,net:16};
const FLDS='World Body Obj terr o b dark no Ev fire cartst B_at B_hold B_worn B_in B_on B_dir B_free B_stun B_caught B_wanted B_verb B_phase B_tgt B_item B_illegal B_chase B_note B_nk B_nage B_vent B_friendly O_k O_st O_known O_param O_at O_home O_hp O_by O_occ'.split(' ');
let mod=null;
function bytes(){ if(G.PB_BYTES) return G.PB_BYTES; const s=atob(G.PB_WASM),b=new Uint8Array(s.length); for(let i=0;i<b.length;i++) b[i]=s.charCodeAt(i); return G.PB_BYTES=b; }
class Jail{
  constructor(){ mod=mod||new WebAssembly.Module(bytes()); this.x=new WebAssembly.Instance(mod,{}).exports; this.F={}; FLDS.forEach((f,i)=>this.F[f]=this.x.w_info(i)); const b=this.x.memory.buffer; this.u8=new Uint8Array(b); this.i8=new Int8Array(b); this.i16=new Int16Array(b); this.i32=new Int32Array(b); this.f32=new Float32Array(b); this.wp=this.x.w_ptr(); }
  set(o){ for(const k in o) this.x.c_set(SET[k],+o[k]); }
  load(m,id){ const x=this.x; x.j_clear(m.T||480,m.rolls||0,m.cart0||70,m.cartper||170,id||1); for(let i=0;i<N;i++) x.j_terr(i,m.terr[i]); for(const b of m.bodies) x.j_body(b[0],b[1]); for(const o of m.objs) x.j_obj(o[0],o[1],o[2]||0); x.j_finish(); this.map=m; }
  stat(){ const p=this.x.s_ptr()>>2; return Array.from(this.f32.subarray(p,p+8)); }
  body(i){ const f=this.F,p=this.wp+f.b+i*f.Body,u=this.u8,s=this.i8,h=this.i16; return {id:i,on:u[p+f.B_on],at:h[(p+f.B_at)>>1],hold:[s[p+f.B_hold],s[p+f.B_hold+1]],worn:s[p+f.B_worn],in:s[p+f.B_in],dir:u[p+f.B_dir],free:u[p+f.B_free],stun:u[p+f.B_stun],caught:u[p+f.B_caught],wanted:u[p+f.B_wanted],verb:u[p+f.B_verb],phase:u[p+f.B_phase],tgt:h[(p+f.B_tgt)>>1],item:s[p+f.B_item],illegal:u[p+f.B_illegal],chase:s[p+f.B_chase],note:[u[p+f.B_note],u[p+f.B_note+1],u[p+f.B_note+2]],nk:u[p+f.B_nage]<12?u[p+f.B_nk]:0,vent:u[p+f.B_vent],friendly:u[p+f.B_friendly]}; }
  obj(i){ const f=this.F,p=this.wp+f.o+i*f.Obj,u=this.u8,h=this.i16; return {id:i,k:u[p+f.O_k],st:u[p+f.O_st],known:u[p+f.O_known],param:u[p+f.O_param],at:h[(p+f.O_at)>>1],home:h[(p+f.O_home)>>1],hp:h[(p+f.O_hp)>>1],by:this.i8[p+f.O_by],occ:u[p+f.O_occ]}; }
  no(){ return this.i32[(this.wp+this.F.no)>>2]; }
  terr(){ const p=this.wp+this.F.terr; return this.u8.subarray(p,p+N); }
  dark(){ return this.u8[this.wp+this.F.dark]; } fire(){ return this.i16[(this.wp+this.F.fire)>>1]; } cartst(){ return this.i8[this.wp+this.F.cartst]; }
  snap(r){ const p=this.x.sn_get(r)>>2,n=this.x.sn_size()>>2; return this.f32.slice(p,p+n); }
  unsnap(r,a){ const p=this.x.sn_get(r)>>2; this.f32.set(a,p); this.x.sn_set(r); }
  events(){ const n=this.x.e_n(),p=this.x.e_ptr(),s=this.F.Ev,r=[]; for(let i=0;i<n;i++){ const q=p+i*s,h=q>>1; r.push({t:this.i16[h],e:E[this.u8[q+2]],who:this.i8[q+3],a:this.i16[h+2],b:this.i16[h+3],c:this.i16[h+4]}); } return r; }
}
// 글자 그림을 감옥으로
const TC={'.':0,'#':1,'%':2,'=':3,'x':4,' ':5,',':6,':':7}, OC={K:1,S:2,U:3,H:4,C:5,R:6,P:7,X:8,L:9,T:10,V:11,v:11,M:12,F:13,A:14,b:15,D:16,d:17,e:18};
function parse(def){ const g=def.map, terr=new Uint8Array(N), objs=[], bodies=[], oy=(H-g.length)>>1, ox=(W-Math.max(...g.map(r=>r.length)))>>1; const at=(x,y)=>(g[y]||'')[x]||'.'; const late=[]; let ng=0,nd=0;
  for(let y=0;y<g.length;y++) for(let x=0;x<g[y].length;x++){ const c=g[y][x],i=(y+oy)*W+x+ox; if(c in TC){ terr[i]=TC[c]; continue; } late.push([c,x,y,i]); }
  for(const [c,x,y,i] of late){ const n={}; for(const [dx,dy] of [[1,0],[-1,0],[0,1],[0,-1],[1,1],[-1,-1],[1,-1],[-1,1]]){ const t=TC[at(x+dx,y+dy)]; if(t>=5) n[t]=(n[t]||0)+(dx*dy?1:2); } const f=(def.floor&&def.floor[c]!==undefined)?def.floor[c]:+(Object.entries(n).sort((a,b)=>b[1]-a[1])[0]||[5])[0]; terr[i]='Dde'.includes(c)?(n[5]||n[7]?5:6):f; }
  const key=[]; for(const [c,x,y,i] of late){ if('123'.includes(c)) bodies.push([+c-1,i]); else if(c==='G'||c==='g'){ bodies.push([3+ng,i]); if(c==='g') key.push(ng+1); ng++; } else if(c==='W') bodies.push([7+nd++,i]); else if(c!=='b'&&c!=='M') objs.push([OC[c],i,c==='v'?1:0]); }
  for(const k of key) objs.push([1,bodies.find(b=>b[0]===2+k)[1],k]);
  for(const [c,x,y,i] of late){ if(c==='b'){ let b=0,bd=1e9; for(const q of bodies) if(q[0]<3){ const d=Math.abs(q[1]%W-i%W)+Math.abs((q[1]/W|0)-(i/W|0)); if(d<bd){bd=d;b=q[0];} } objs.push([15,i,b]); } if(c==='M'){ let bd=-1,dd=0; [1,-1,W,-W].forEach((s,d)=>{ let n=0,j=i+s; while(terr[j]>=5||terr[j]===3||terr[j]===4||terr[j]===0&&n<3){ n++; j+=s; if(n>9)break; } if(n>bd){bd=n;dd=d;} }); objs.push([12,i,dd]); } }
  return Object.assign({},def,{terr,objs,bodies}); }
G.PB={W,H,N,T,K,V,E,M,GATE,Jail,parse};
})(typeof globalThis!=='undefined'?globalThis:self);
