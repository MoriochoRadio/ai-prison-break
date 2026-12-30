// 페이지 전체를 가짜 브라우저(jsdom)로 켜고 눌러 봅니다. npm i --no-save jsdom @napi-rs/canvas 뒤에 npm run test:page
const {test}=require('node:test'),assert=require('assert'),open=require('./browserish.cjs');
const tab=(p,t)=>p.click(p.w.document.querySelector(`[data-tab=${t}]`));

test('컴퓨터 크기: 연습, 필름, 명장면, 대결, 짓기까지 눌러 본다',async()=>{
  const p=open({url:'https://example.test/?map=crumb&seed=3'}); try{
    assert.ok(await p.until(()=>p.w.PB_APP&&p.w.PB_APP.play,15000),'첫 하루가 보인다');
    p.click(p.w.document.querySelector('[data-pace="0"]')); p.click('go');
    assert.ok(await p.until(()=>p.w.PB_APP.film,30000),'필름이 나온다'); assert.ok(p.$('news').children.length>0);
    p.click('go'); p.click('crossBtn'); assert.ok(await p.until(()=>!p.$('crossBtn').disabled&&p.$('crossText').textContent.length>5,30000),'대결 결과가 나온다');
    tab(p,'wall'); assert.ok(p.$('posters').children.length>0,'명장면 벽에 걸린다');
    tab(p,'build'); assert.ok(await p.until(()=>p.$('verdict').textContent.length>3,10000),'검사기가 답한다');
    assert.deepEqual(p.errors,[]);
  } finally { p.close(); } });

test('폰 크기: 모든 감옥이 열리고 하루가 돈다',async()=>{
  for(const id of ['crumb','laundry','camera','dogs','duo','iron']){ const p=open({width:390,height:844,dpr:3,url:'https://example.test/?map='+id}); try{ assert.ok(await p.until(()=>p.w.PB_APP&&p.w.PB_APP.play,15000),id); await p.wait(300); assert.deepEqual(p.errors,[],id); } finally { p.close(); } } });

test('감옥 주소를 열면 그 감옥이 뜨고, 망가진 주소는 조용히 넘어간다',async()=>{
  const a=open({url:'https://example.test/'}); let code,name; try{ await a.wait(300); const m=a.w.PB.parse(a.w.PB_MAPS[3]); code=a.w.PB_BUILD.enc(m); name=m.name; } finally { a.close(); }
  for(const [h,want] of [[code,name],['엉터리',null],['AAAA',null]]){ const b=open({url:'https://example.test/#j='+h}); try{ assert.ok(await b.until(()=>b.w.PB_APP&&b.w.PB_APP.play,15000)); assert.deepEqual(b.errors,[]); if(want) assert.ok(b.$("mapSel")?.selectedOptions[0].textContent.includes(want)); } finally { b.close(); } } });

test('준비된 감옥은 주소로 보냈다 받아도 그대로고, 이상한 주소는 걸러진다',async()=>{ const p=open({url:'https://example.test/'}); try{ await p.wait(300); const B=p.w.PB_BUILD,PB=p.w.PB; const same=(a,b)=>assert.equal(JSON.stringify(a),JSON.stringify(b));
  for(const d of p.w.PB_MAPS){ const m=PB.parse(d),q=B.dec(B.enc(m)); same([...q.terr],[...m.terr]); same(q.objs,m.objs.map(o=>[o[0],o[1],o[2]||0])); same(q.bodies,m.bodies); if(m.cartper) assert.equal(q.cartper,m.cartper); }
  const q=B.unpack(JSON.stringify(['가',9,'z5'.repeat(20),[[9,40,0],[9,41,0],[2,40,0],[99,42,0],[2,'x',0],[1,43,3]],[[0,60],[0,61],[7,3],[9,62]]])); same(q.objs,[[9,40,0]]); same(q.bodies,[[0,60]]); assert.equal(q.rolls,2); assert.equal(q.terr[0],0);
  assert.throws(()=>B.unpack(JSON.stringify(['가',0,'z5'.repeat(20),[],[[3,60]]]))); } finally { p.close(); } });

test('폰에서는 손가락을 뗀 칸에 물건이 놓이고, 벽은 빈틈없이 그려진다',async()=>{ const p=open({width:390,height:844,dpr:2,url:'https://example.test/'}); try{ await p.until(()=>p.w.PB_APP&&p.w.PB_APP.play,15000); tab(p,'build'); await p.wait(200); const ed=p.w.PB_APP.ed,S=ed.st,cv=p.$('ed'); ed.empty(); ed.sync();
  const at=(x,y)=>y*28+x,ev=(t,x,y,type='touch')=>{ const e=new p.w.MouseEvent(t,{bubbles:true,cancelable:true,clientX:S.ox+(x+.5)*S.S,clientY:(y+.5)*S.S}); Object.defineProperty(e,'pointerType',{value:type}); (/up|cancel/.test(t)?p.w:cv).dispatchEvent(e); }; const pick=n=>p.click([...p.$('palette').querySelectorAll('button')].find(b=>b.textContent.startsWith(n)));
  pick('비누'); ev('pointerdown',8,8); assert.equal(p.$('lens').hidden,false); ev('pointermove',10,9); ev('pointerup',10,9); assert.equal(p.$('lens').hidden,true); const soap=ed.m.objs.filter(o=>o[0]===7); assert.equal(soap.length,1); assert.equal(soap[0][1],at(10,9));
  ev('pointerdown',12,8); ev('pointercancel',12,8); assert.equal(ed.m.objs.filter(o=>o[0]===7).length,1);
  pick('벽'); ev('pointerdown',7,6); ev('pointermove',14,6); ev('pointerup',14,6); for(let x=7;x<=14;x++) assert.equal(ed.m.terr[at(x,6)],1); pick('울타리'); ev('pointerdown',7,12,'mouse'); ev('pointermove',12,12,'mouse'); ev('pointerup',12,12,'mouse'); for(let x=7;x<=12;x++) assert.equal(ed.m.terr[at(x,12)],4);
  assert.deepEqual(p.errors,[]); } finally { p.close(); } });
