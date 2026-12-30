// 하루를 화면에 다시 그리기 위한 기록. 바뀐 것만 적어 작게 담습니다.
PB_PART(function(G){
const PB=G.PB,{W,H,N,K}=PB;
const HEAD=3,BL=5,OL=2;
function rec(j,done){ // 지금 켜 둔 하루(d_start 뒤)를 끝까지 돌리며 적기
  const no=j.no(),L=HEAD+9*BL+no*OL; let prev=new Int16Array(L).fill(-999); const out=[]; const cur=new Int16Array(L); let n=0; const bricks=[]; for(let i=0;i<no;i++) if(j.obj(i).k===K.BRICK) bricks.push(i);
  const snap=()=>{ cur[0]=j.dark(); cur[1]=j.fire(); cur[2]=j.cartst(); const terr=j.terr(); for(let b=0;b<9;b++){ const o=HEAD+b*BL,c=j.body(b); const h=i=>i>=0?j.obj(i).k:0; cur[o]=c.on?c.at:-1; cur[o+1]=c.dir|(c.stun?4:0)|(c.stun===255?8:0)|(c.in>=0?16:0)|(c.vent?32:0)|(c.worn>=0?64:0)|(c.illegal?128:0)|(c.free?256:0)|(c.wanted?512:0)|(c.phase&&c.verb>1?1024:0); cur[o+2]=h(c.hold[0])|h(c.hold[1])<<5|(c.hold[0]>=0&&j.obj(c.hold[0]).occ?1024:0); cur[o+3]=Math.min(8,Math.max(...c.note))|(c.chase+1)<<4|(c.nk<<8); cur[o+4]=c.in>=0?c.in:c.vent?c.vent-1:-1; }
    for(let i=0;i<no;i++){ const o=HEAD+9*BL+i*OL,q=j.obj(i); cur[o]=q.at; cur[o+1]=Math.min(31,q.k===K.BRICK?(terr[q.at]===8?1:0):q.st)|(q.by+1)<<5|q.occ<<9; }
    const at=out.length; out.push(0); let c=0; for(let i=0;i<L;i++) if(cur[i]!==prev[i]){ out.push(i,cur[i]); prev[i]=cur[i]; c++; } out[at]=c; n++; };
  snap(); while(!j.x.d_tick()){ snap(); if(done&&done()) break; } snap(); const kinds=[],params=[]; for(let i=0;i<no;i++){ const o=j.obj(i); kinds.push(o.k); params.push(o.param); }
  return {n,L,no,kinds,params,data:Int16Array.from(out)}; }
class Trace{
  constructor(tr,terr){ this.tr=tr; this.base=terr; const {n,L,data}=tr; const F=this.F=new Int16Array(n*L); let p=0; const cur=new Int16Array(L); for(let t=0;t<n;t++){ const c=data[p++]; for(let i=0;i<c;i++){ cur[data[p]]=data[p+1]; p+=2; } F.set(cur,t*L); } this.n=n; }
  at(time){ const {L,no,kinds,params}=this.tr,F=this.F; const t=Math.max(0,Math.min(this.n-1,time)),a=Math.floor(t),b=Math.min(this.n-1,a+1),f=t-a,A=a*L,B=b*L; const terr=this.base.slice(),bodies=[],objs=[],block=new Uint8Array(N);
    const lerp=(p,q)=>{ const x0=p%W,y0=p/W|0,x1=q%W,y1=q/W|0; if(Math.abs(x0-x1)+Math.abs(y0-y1)>2) return f<.5?[x0,y0]:[x1,y1]; return [x0+(x1-x0)*f,y0+(y1-y0)*f]; };
    for(let i=0;i<no;i++){ const o=HEAD+9*BL+i*OL,pa=F[A+o],pb=F[B+o],v=F[A+o+1],k=kinds[i]; const st=v&31,by=((v>>5)&15)-1,occ=(v>>9)&7; if(k===K.BRICK){ if(st) terr[pa]=8; continue; } const q={id:i,k,at:pa,st,by,occ,param:params[i]}; if(k===K.CART&&pa>=0&&pb>=0&&by<0){ const [x,y]=lerp(pa,pb); q.x=x; q.y=y; } if(k===K.CAM){ const ph=(Math.floor(a/12))&3; q.dir=ph===1?[3,2,0,1][params[i]&3]:ph===3?[2,3,1,0][params[i]&3]:params[i]&3; } if(by<0&&pa>=0){ if(k===K.CRATE||k===K.CART||k===K.BIN) block[pa]=1; if(k>=K.DOOR&&k<=K.EDOOR&&!st) block[pa]=1; } objs.push(q); }
    for(let c=0;c<9;c++){ const o=HEAD+c*BL,pa=F[A+o]; if(pa<0) continue; const pb=F[B+o],v=F[A+o+1],h=F[A+o+2],e=F[A+o+3],w=F[A+o+4]; const [x,y]=lerp(pa,pb); bodies.push({id:c,on:1,at:pa,x,y,moving:pa!==pb,dir:F[B+o+1]&3,stun:v&8?255:v&4?1:0,in:v&16,vent:v&32,worn:v&64,illegal:v&128,free:v&256,wanted:v&512,act:v&1024,hold:c<3?[h&31,(h>>5)&31]:null,key:c>=3&&c<7&&(h&31)===K.KEY,pushocc:h&1024,note:e&15,chase:((e>>4)&15)-1,nk:e>>8,where:w,licked:(v&4)&&c<3&&false}); if(v&32&&w>=0){ const q=objs.find(z=>z.id===w); if(q) q.eyes=1; } }
    // 핥힌 죄수: 감방이 아닌 데서 못 움직임
    for(const b of bodies) if(b.id<3&&b.stun===1&&b.at!==F[HEAD+b.id*BL]) b.licked=true;
    return {t,terr,bodies,objs,block,dark:F[A],fire:F[A+1]}; }
  flag(c,t){ return this.F[Math.max(0,Math.min(this.n-1,t))*this.tr.L+HEAD+c*BL+1]; }
  pos(c,t){ return this.F[Math.max(0,Math.min(this.n-1,t))*this.tr.L+HEAD+c*BL]; }
}
const b64=a=>{ const u=new Uint8Array(a.buffer,a.byteOffset,a.byteLength); let s=''; for(let i=0;i<u.length;i+=8192) s+=String.fromCharCode.apply(null,u.subarray(i,i+8192)); return btoa(s); };
const un64=s=>{ const t=atob(s),u=new Uint8Array(t.length); for(let i=0;i<u.length;i++) u[i]=t.charCodeAt(i); return new Int16Array(u.buffer); };
G.PB_TRACE={rec,Trace,b64,un64};
});
