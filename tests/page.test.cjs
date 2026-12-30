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
