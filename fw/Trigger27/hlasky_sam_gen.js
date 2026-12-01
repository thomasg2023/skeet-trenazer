const SamJs = require('sam-js/dist/samjs.common.js');
const fs = require('fs');
const H = [['home','Home'],['shooting','Shooting'],['loading','Loading'],['endload','End load'],['connect','Connect'],['disconnect','Disconnect'],
 ['fullbat','Full battery'],['halfbat','Half battery'],['shutdown','Shut down'],['charging','Charging'],['fullmem','Full memory'],['error','Error']];
const sam = new SamJs({ speed: 72, pitch: 48, throat: 128, mouth: 128 });
for (const [k, t] of H) {
  const buf = sam.buf8(t);                  // 8bit unsigned, 22050 Hz
  const n = buf.length, h = Buffer.alloc(44);
  h.write('RIFF', 0); h.writeUInt32LE(36 + n, 4); h.write('WAVEfmt ', 8); h.writeUInt32LE(16, 16); h.writeUInt16LE(1, 20); h.writeUInt16LE(1, 22);
  h.writeUInt32LE(22050, 24); h.writeUInt32LE(22050, 28); h.writeUInt16LE(1, 32); h.writeUInt16LE(8, 34); h.write('data', 36); h.writeUInt32LE(n, 40);
  fs.writeFileSync(`sam_${k}.wav`, Buffer.concat([h, Buffer.from(buf)])); console.log(k, (n / 22050).toFixed(2) + ' s');
}
