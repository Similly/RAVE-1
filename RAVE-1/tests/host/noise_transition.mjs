// SPDX-License-Identifier: GPL-3.0-only
// Null test: subtract two identical JAM renders, one with the noise layer muted.
import fs from 'node:fs';
import assert from 'node:assert/strict';
const wasm = await WebAssembly.compile(fs.readFileSync(process.argv[2]));
async function boot() {
  const stub = new Proxy({}, {get: () => () => 0});
  const {exports: x} = await WebAssembly.instantiate(wasm, {env:stub, wasi_snapshot_preview1:stub});
  x._initialize?.();
  x.web_master(2800);
  x.web_seed(0);
  x.web_boot();
  return x;
}
const a = await boot(), b = await boot();
const power = [0,0,0], count = [0,0,0];
const sr = 44100;
for (let frame=0;frame<330*sr;frame+=128) {
  if(frame === 128*350)b.web_keys(1<<14); // white key 9
  if(frame === 128*380)b.web_keys(0);
  a.web_render(128);
  b.web_render(128);
  if(frame<311*sr)continue;
  const window=frame<317*sr?0:frame<324*sr?1:2;
  for(const out of ['web_out_l','web_out_r']){
    const x=new Float32Array(a.memory.buffer,a[out](),128);
    const y=new Float32Array(b.memory.buffer,b[out](),128);
    for(let i=0;i<128;i++)power[window]+=(x[i]-y[i])**2;
    count[window]+=128;
  }
}
const levels=power.map((p,i)=>10*Math.log10(p/count[i]));
console.log(process.argv[2], 'before / outro / after (dBFS)',levels.map(v=>v.toFixed(1)));
assert.ok(levels.every(Number.isFinite)&&Math.max(...levels)-Math.min(...levels)<3,'Unexpected noise level change');
