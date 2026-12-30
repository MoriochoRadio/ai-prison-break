// 사건 기록을 우리말로 풀어 쓰기. 여기 적히는 말은 모두 실제 기록에서 나옵니다.
PB_PART(function(G){
const PB=G.PB,{K,M,W}=PB;
const NAME={1:'열쇠',2:'숟가락',3:'간수복',4:'이불',5:'쿠키',6:'라디오',7:'비누',8:'상자',9:'세탁 카트',10:'큰 통',11:'환풍구',12:'카메라',13:'두꺼비집',14:'화재 경보기',15:'침대',16:'문',17:'잠긴 문',18:'전자문',19:'낡은 벽',20:'울타리'};
const WHO=['바삭이','촉촉이','초코칩','뒤뚱 반장','꽈당 간수','꾸벅 간수','깜빡 간수','뭉치','복실이'];
const has=s=>{ const c=s.charCodeAt(s.length-1)-0xac00; return c>=0&&c<11172&&c%28>0; }, rieul=s=>{ const c=s.charCodeAt(s.length-1)-0xac00; return c%28===8; };
const J=(s,a)=>{ const t={'을':['을','를'],'이':['이','가'],'은':['은','는'],'과':['과','와'],'으로':['으로','로']}[a]; return s+(a==='으로'&&rieul(s)?'로':has(s)?t[0]:t[1]); };
// 방 이름은 안에 있는 물건으로 붙임
function rooms(j){ const p=j.x.w_room(),room=j.u8.slice(p,p+PB.N),terr=j.map.terr,nm={}; const cnt={}; for(let i=0;i<PB.N;i++) if(room[i]){ const c=cnt[room[i]]=cnt[room[i]]||{}; c[terr[i]]=(c[terr[i]]||0)+1; }
  for(const [k,at] of j.map.objs){ const r=room[at]; if(!r) continue; const pr={15:['감방',9],9:['세탁실',8],3:['탈의실',7],13:['배전실',7],1:['열쇠방',5],5:['식당',3],2:['식당',3]}[k]; if(pr&&(!nm[r]||nm[r][1]<pr[1])) nm[r]=pr; }
  const out={}; for(const r in cnt){ const t=+Object.entries(cnt[r]).sort((a,b)=>b[1]-a[1])[0][0]; out[r]=t===0?'바깥':nm[r]?nm[r][0]:t===7?'마당':t===6?'간수 구역':'복도'; } return at=>at<0?'':(room[at]?out[room[at]]:'문간'); }
function clock(t){ return t>=60?Math.floor(t/60)+'분 '+(t%60?t%60+'초':''):t+'초'; }
// 하루의 기록 → 문장들. who를 주면 그 죄수와 얽힌 일만.
function tell(j,ev,names){ const where=rooms(j); const kind=i=>i>=0&&i<100?j.obj(i).k:0, nm=i=>NAME[kind(i)]||'무언가', B=i=>WHO[i]||'누군가'; const out=[]; const di=[-1,-1,-1]; let last={}; const hm={}; // 같은 간수의 "어?"는 가끔만
  const add=(e,who,text,big)=>out.push({t:e.t,who,text:text.trim(),big:big||0,d:who>=0&&who<3?di[who]:-1,e:e.e,a:e.a});
  for(const e of ev){ const w=e.who; const P=w<3&&w>=0;
    switch(e.e){
    case 'DECIDE': if(P){ di[w]++; last[w]=e; } break;
    case 'TAKE': if(out.length&&out[out.length-1].e==='PUSH'&&out[out.length-1].t===e.t) break; add(e,w,J(nm(e.a),'을')+(kind(e.a)===K.CRATE?' 번쩍 듦':kind(e.a)===K.CART?' 붙잡음':' 슬쩍함')); break;
    case 'STEAL': add(e,w,B(e.b)+' 허리춤에서 '+J(nm(e.a),'을')+' 빼냄',1); break;
    case 'ENTER': add(e,w,kind(e.a)===K.VENT?'환풍구로 기어 들어감':(kind(e.a)===K.CART?'세탁 카트에 숨음':'큰 통에 숨음'),1); break;
    case 'LEAVE': add(e,w,J(nm(e.a),'으로').replace(/으?로$/,'')+'에서 나옴'); break;
    case 'CRAWL': add(e,w,where(j.map.objs[e.a]?j.map.objs[e.a][1]:-1)+' 환풍구로 나옴',1); break;
    case 'WEAR': add(e,w,'간수복으로 갈아입음',1); break;
    case 'DUG': add(e,w,'벽에 구멍을 냄',1); break;
    case 'UNSCREW': add(e,w,'숟가락으로 환풍구 나사를 다 풂',1); break;
    case 'COVER': add(e,w,'카메라에 '+J(nm(e.b),'을')+' 덮어씌움',1); break;
    case 'DUMMY': add(e,w,'침대에 '+J(nm(e.b),'으로')+' 가짜 사람을 만듦',1); break;
    case 'GIVE': add(e,w,B(e.b)+'에게 '+J(nm(e.a),'을')+' 건넴',1); break;
    case 'PLACE': add(e,w,nm(e.b)+(kind(e.a)===K.CRATE||kind(e.a)===K.CART?' 앞에 ':'에 ')+J(nm(e.a),'을')+(kind(e.a)===K.RADIO?' 틀어 놓음':' 놓음')); break;
    case 'ALARM': add(e,w,'화재 경보기를 누름. 전자문이 다 열림',1); break;
    case 'FUSE': add(e,w,'두꺼비집을 내림. 온 감옥이 캄캄해짐',1); break;
    case 'CLIMB': add(e,w,'울타리를 넘음',1); break;
    case 'TAIL': add(e,w,e.b?'물건이 괴어 둔 문으로 빠져나감':'닫히는 문 틈으로 따라 들어감',1); break;
    case 'KEYDOOR': add(e,w,'열쇠로 문을 엶'); break;
    case 'EDOOR': add(e,w,'간수인 척 전자문을 통과함',1); break;
    case 'ALARMDOOR': add(e,w,'경보에 열린 문으로 지나감',1); break;
    case 'HOLE': if(!out.length||out[out.length-1].e!=='HOLE') add(e,w,'벽 구멍을 지나감'); break;
    case 'PUSH': add(e,w,'안에 친구가 숨은 카트를 밀기 시작함',1); break;
    case 'CATCH': add(e,e.a,B(w)+'에게 들켜 감방으로 돌아감',1); break;
    case 'ESCAPE': add(e,w,'탈옥 성공',2); break;
    case 'NOTICE': if(e.b){ const l=out[out.length-1]; if(l&&l.e==='NOTICE'&&l.who===w&&e.t-l.t<=8) out.pop(); } else if(e.t-(hm[w]||-99)<25){ hm[w]=e.t; break; } else hm[w]=e.t; add(e,w,e.b?'"거기 서!" '+J(B(e.a),'을')+' 쫓기 시작':'"어?" 하고 고개를 갸웃함'); break;
    case 'LOST': add(e,w,J(B(e.a),'을')+' 놓침'); break;
    case 'EAT': add(e,w,J(B(e.b),'이')+' 준 쿠키에 정신이 팔림',1); break;
    case 'LICK': add(e,w,J(B(e.a),'을')+' 넘어뜨리고 얼굴을 핥음',1); break;
    case 'SLIP': add(e,w,'비누를 밟고 미끄러짐',1); break;
    case 'INSPECT': if(e.b&&!out.slice(-3).some(l=>l.t===e.t&&l.who===w&&/REPAIR|MISSING|WANTED/.test(l.e))) add(e,w,J(nm(e.a),'을')+' 살펴보다 수상한 걸 찾음'); break;
    case 'REPAIR': add(e,w,J(nm(e.a),'을')+' 고쳐 놓음'); break;
    case 'MISSING': add(e,w,J(nm(e.a),'이')+(e.b?' 허리춤에 없는 걸 뒤늦게 알아챔':' 없어진 걸 알아챔')+(kind(e.a)===K.UNIFORM?'. 이제 위장이 안 통함':kind(e.a)===K.KEY?'. 자물쇠를 바꿈':''),1); break;
    case 'FOUND': add(e,-1,'카메라가 '+J(B(e.b),'을')+' 잡아냄',1); break;
    case 'LIGHTS': add(e,w,'불이 다시 켜짐'); break;
    case 'ROLL': add(e,-1,'점호 시간',1); break;
    case 'FOOLED': add(e,w,'점호: 침대 속 가짜가 통함',1); break;
    case 'WANTED': w>=3?add(e,w,'이불을 들춰 보고 가짜인 걸 알아챔',1):add(e,-1,'점호: '+J(B(e.a),'이')+' 없는 게 들통남',1); break;
    case 'FRISK': add(e,w,B(e.a)+' 몸수색: '+(e.b?'딱 걸림':'아무것도 안 나옴')); break;
    case 'CARTGO': add(e,-1,'세탁 카트가 바깥으로 출발'); break;
    } }
  return out; }
G.PB_STORY={tell,clock,rooms,NAME,J,WHO};
});
