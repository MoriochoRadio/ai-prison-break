#!/bin/sh
# core/의 C 코드를 WebAssembly로 바꿔 src/core.js에 글자로 담습니다. clang과 lld가 필요합니다.
set -e; cd "$(dirname "$0")/.."; mkdir -p out
clang --target=wasm32 -O3 -msimd128 -mbulk-memory -ffast-math -nostdlib -fvisibility=hidden -Wall -Wno-unused -Wno-missing-braces -Wl,--no-entry -Wl,--export-dynamic -Wl,--strip-all -Wl,-z,stack-size=1048576 -o out/core.wasm core/web.c
node -e '
const b=require("fs").readFileSync("out/core.wasm").toString("base64");
require("fs").writeFileSync("src/core.js","// tools/build.sh가 core/ 의 C 코드에서 만든 파일입니다. 직접 고치지 마세요.\n(typeof globalThis!==\"undefined\"?globalThis:self).PB_WASM=\""+b+"\";\n");
console.log("core.js", b.length);'
