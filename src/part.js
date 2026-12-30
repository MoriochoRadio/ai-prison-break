// 같은 코드를 페이지, 웹 워커, node에서 함께 쓰게 하는 이음매
(function(G){ const parts=[]; G.PB_PART=f=>{ parts.push('('+f+')(self);'); f(G); }; G.PB_SOURCE=()=>'self.PB_PART=f=>f(self);self.PB_WASM='+JSON.stringify(G.PB_WASM)+';\n'+parts.join('\n'); })(typeof globalThis!=='undefined'?globalThis:self);
