/* „Co spoušť vidí“ – samokontrola zapojení (firmware 34+, řádek „H …“). Sdílí servis.html a zaznam.html. */
(function () {
  const PRE = {
    smisene_zapojeni: ['bad', 'Zapojení vypadá smíšeně – něco je podle zapojení 1 (společné GND) a něco podle zapojení 2 (dvojice pinů). Zkontroluj dráty podle obrázku.'],
    vypinac_na_GND_misto_D5: ['warn', 'Vypínač je na GND místo na D5. Funguje to, ale podle zapojení 2 patří krajní nožička na D5.'],
    tlacitko_na_GND_nebo_stisknute: ['warn', 'Tlačítko bylo při startu sepnuté (nebo je jeho pin spojený s GND). Pusť ho a dej „Změřit znovu“.'],
    piezo_na_GND_misto_D0: ['warn', 'Piezo je na GND místo na D0. Pípá to, ale podle zapojení 2 patří minus pieza na D0.'],
    'piezo_na_D0_(zapojeni_2?)': ['warn', 'Piezo je na D0 – to je zapojení 2, ale deska jede v zapojení 1. Dej „Zapojení automaticky“.'],
    'spojene_piny_D4-D5_nebo_D7-D8_(zapojeni_2?)': ['warn', 'Piny D4–D5 nebo D7–D8 jsou spojené – to je zapojení 2, ale deska jede v zapojení 1. Dej „Zapojení automaticky“.'],
    zapojeni_ulozeno: ['ok', 'Zapojení deska poznala a uložila – při dalších startech už ho nehádá. Po přepájení dej „Zapojení automaticky“.'],
    zapojeni_odhadnuto: ['warn', 'Zapojení se při startu nedalo poznat (vypínač vypnutý, piezo nenalezeno) – použito naposledy zjištěné. Zapni vypínač a dej „Změřit znovu“.'],
    piezo_nenalezeno: ['warn', 'Piezo nenalezeno – není připojené, má utržený drát, nebo je to aktivní bzučák (ten se takhle změřit nedá).'],
  };
  function text(kod) {
    if (PRE[kod]) return PRE[kod];
    let m = kod.match(/^D(\d+)_na_3V3$/);
    if (m) return ['bad', `Pin D${m[1]} je spojený s 3V3. ${['0', '5', '8', '10'].includes(m[1]) ? 'V zapojení 2 má dělat „zem“ – deska ho kvůli zkratu nebudí. Nejspíš starý vypínač zapojený na 3V3.' : 'Tam 3V3 nepatří – zkontroluj dráty.'}`];
    m = kod.match(/^D(\d+)_na_GND$/);
    if (m) return ['warn', `Pin D${m[1]} je spojený s GND. V zapojení 2 to není potřeba, ale nevadí.`];
    return ['warn', kod.replace(/_/g, ' ')];
  }
  function kv(l) { const o = {}; l.slice(2).trim().split(' ').forEach(p => { const i = p.indexOf('='); if (i > 0) o[p.slice(0, i)] = p.slice(i + 1); }); return o; }
  const esc = s => String(s).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
  function chip(c, t) { return `<span class="hw-chip hw-${c}">${esc(t)}</span>`; }
  function render(el, line) {
    const o = kv(line), z2 = o.zap === '2';
    const piezoOk = o.piezo && o.piezo !== 'nic', piezoSpr = piezoOk && (z2 ? (o.piezo === 'D1-D0' || o.piezo === 'D2-D3') : o.piezo === 'D1-GND');
    const rows = [
      ['Piezo', z2 ? (o.piezo === 'D2-D3' ? 'D2 (+) a D3 (−)' : 'D1 (+) a D0 (−), nebo D2 a D3') : 'D1 (+) a GND',
        piezoOk ? chip(piezoSpr ? 'ok' : 'warn', 'nalezeno ' + o.piezo.replace('-', '–')) : chip('warn', 'nenalezeno'),
        piezoOk ? '' : 'Změřeno při startu podle kapacity pieza.'],
      ['Tlačítko', z2 ? 'D9 a D10' : 'D2 a GND',
        o.tl === 'stisknuto' ? chip('ok', 'STISKNUTO ✓') : chip('idle', 'volné'),
        o.tl === 'stisknuto' ? 'Funguje. Pusť ho.' : 'Zmáčkni – tady se musí ukázat STISKNUTO.'],
      ['Vypínač', z2 ? 'D4 (prostřední) a D5' : 'D3 (GND nebo 3V3)',
        chip(o.vyp === 'ZAP' ? 'ok' : 'idle', o.vyp === 'ZAP' ? 'ZAPNUTO' : 'VYPNUTO'),
        `Přepni ho – stav se musí změnit.${o.vyp_typ && o.vyp_typ !== '?' ? ' Zapíná na ' + o.vyp_typ + '.' : ''}`],
      ['Spínač pod spouští', z2 ? 'D7 a D8 (konektor)' : 'D0 a GND (konektor)',
        o.sps === 'sepnuto' ? chip('ok', 'SEPNUTO ✓') : chip('idle', o.sps_videl === '1' ? 'volný (už sepnul ✓)' : 'volný'),
        'Volitelný. Zmáčkni spoušť – musí se ukázat SEPNUTO.'],
    ];
    const pre = [].concat((o.chyby || '').split(',').filter(Boolean), (o.upoz || '').split(',').filter(Boolean)).map(text);
    const piny = (o.start || '').split(';').filter(Boolean).map(x => { const [p, v] = x.split(':'); return `<span class="hw-pin hw-p${v === 'G' ? 'g' : v === 'V' ? 'v' : 'f'}">${p} ${v === 'G' ? 'GND' : v === 'V' ? '3V3' : 'volný'}</span>`; }).join('');
    el.innerHTML = `
      <div class="hw-head"><b>Zapojení ${esc(o.zap || '?')}</b> <span>${o.rezim === 'auto' ? 'deska ho poznala sama' : o.rezim === 'ulozeno' ? 'poznané při prvním startu a uložené' : 'nastavené ručně'}</span>
        ${pre.some(p => p[0] === 'bad') ? chip('bad', 'CHYBA V ZAPOJENÍ') : pre.length ? chip('warn', 'zkontroluj') : chip('ok', 'vše v pořádku')}</div>
      ${pre.length ? `<ul class="hw-pre">${pre.map(p => `<li class="hw-${p[0]}">${esc(p[1])}</li>`).join('')}</ul>` : ''}
      <div class="hw-tw"><table class="hw-t"><thead><tr><th>Díl</th><th>Piny</th><th>Stav teď</th><th>Test</th></tr></thead>
      <tbody>${rows.map(r => `<tr><td><b>${r[0]}</b></td><td>${r[1]}</td><td>${r[2]}</td><td class="hw-n">${r[3]}</td></tr>`).join('')}</tbody></table></div>
      <p class="hw-n">Piny při startu: ${piny || '–'}${o.par ? ' · spojené dvojice: ' + (o.par.match(/9A|\d\d/g) || []).map(d => d === '9A' ? 'D9–D10' : 'D' + d[0] + '–D' + d[1]).join(', ') : ''}</p>`;
  }
  const css = `
  .hw-box{display:flex;flex-direction:column;gap:8px}
  .hw-head{display:flex;flex-wrap:wrap;gap:8px;align-items:center}.hw-head span{color:var(--muted,#777);font-size:13px}
  .hw-chip{display:inline-block;padding:2px 9px;border-radius:999px;font-size:12.5px;font-weight:700;white-space:nowrap}
  .hw-ok{background:#1f9d55;color:#fff}.hw-warn{background:#e8a317;color:#1a1a1a}.hw-bad{background:#d64545;color:#fff}.hw-idle{background:rgba(128,128,128,.22);color:inherit}
  .hw-pre{margin:0;padding-left:18px;font-size:14px}.hw-pre li.hw-bad{background:none;color:#d64545;font-weight:600}.hw-pre li.hw-warn{background:none;color:inherit}
  .hw-tw{overflow-x:auto}.hw-t{width:100%;border-collapse:collapse;font-size:14px}.hw-t th,.hw-t td{text-align:left;padding:6px 5px;border-bottom:1px solid rgba(128,128,128,.25);vertical-align:top}
  .hw-t th{font-size:11px;text-transform:uppercase;letter-spacing:.05em;color:var(--muted,#777)}.hw-n{color:var(--muted,#777);font-size:12.5px}
  .hw-pin{display:inline-block;margin:2px 4px 0 0;padding:1px 6px;border-radius:5px;font:600 11.5px ui-monospace,Menlo,monospace}
  .hw-pf{background:rgba(128,128,128,.18)}.hw-pg{background:#2c3e50;color:#fff}.hw-pv{background:#d64545;color:#fff}`;
  const st = document.createElement('style'); st.textContent = css; document.head.appendChild(st);
  // řádek „B 4.05 91 usb=1 nabiji=1“ → napětí baterky (posílá ho spoušť každých 10 s a na příkaz „baterka“)
  function bat(el, line) { if (!el) return; const p = line.trim().split(/\s+/), v = parseFloat(p[1]), pc = parseInt(p[2]), o = {};
    p.slice(3).forEach(x => { const i = x.indexOf('='); if (i > 0) o[x.slice(0, i)] = x.slice(i + 1); });
    const t = isNaN(v) ? '–' : v.toFixed(2).replace('.', ',') + ' V';
    el.innerHTML = `<b>Baterka:</b> ${t}${pc >= 0 ? ' · ' + pc + ' %' : ' · nepřipojená'}${o.usb === '1' ? ' · USB' : ''}${o.nabiji === '1' ? ' · nabíjí se' : ''}` +
      (pc >= 0 && pc < 15 ? ' ' + chip('bad', 'slabá') : pc >= 0 && pc < 40 ? ' ' + chip('warn', 'nabít') : '') +
      ` <span class="hw-n">(${new Date().toLocaleTimeString('cs-CZ')})</span>`; }

  // v46: deník spouště – proč usnula / proč nastartovala (příkaz „denik“, řádky „J …“)
  const PIN_P0 = { 2: 'D0', 3: 'D1', 28: 'D2', 29: 'D3', 4: 'D4', 5: 'D5' }, PIN_P1 = { 11: 'D6', 12: 'D7', 13: 'D8', 14: 'D9', 15: 'D10' };
  function budil(b) { if (!b) return ''; const [a, c] = b.split('/').map(x => parseInt(x, 16) || 0), out = [];
    for (const k in PIN_P0) if (a & (1 << k)) out.push(PIN_P0[k]); for (const k in PIN_P1) if (c & (1 << k)) out.push(PIN_P1[k]);
    return out.length ? ' – probudil pin ' + out.join(', ') : ''; }
  const PROC = { necinnost: 'usnula – dlouho bez pohybu', baterka: 'usnula – slabá baterka', vypinac: 'usnula – vypínač na VYP' };
  const START = { usb: 'nastartovala – probudilo ji připojení USB', probuzeni: 'nastartovala – probuzena tlačítkem / vypínačem', reset: 'nastartovala – tlačítko RESET',
    hlidac: 'RESTART HLÍDAČEM – program se zasekl!', zapnuti: 'nastartovala – zapnutí napájení', sw: 'nastartovala – restart programem', zamrznuti: 'RESTART – procesor zamrzl!' };
  function denikRadek(t) {
    const o = kv(t), cas = o.t ? (s => s >= 3600 ? Math.floor(s / 3600) + ' h ' + Math.floor(s % 3600 / 60) + ' min' : s >= 60 ? Math.floor(s / 60) + ' min ' + s % 60 + ' s' : s + ' s')(parseInt(o.t)) + ' od startu' : '';
    const [vs, vt] = (o.vyp || '').split('/'), vyp = !o.vyp ? '' : (vt === '1' ? (vs === '1' ? 'ZAP' : 'VYP') : (vs === '0' ? 'ZAP' : 'VYP'));
    let co = t.split(' ')[0], txt = t, cls = 'ok';
    if (co === 'USPANI') { const pr = t.split(' ')[1]; txt = PROC[pr] || ('usnula – ' + pr); cls = 'warn'; if (/zruseno/.test(t)) { txt = 'uspání zrušeno – vrátilo se USB, restart'; cls = 'ok'; } }
    else if (co === 'START') { const d = t.split(' ')[1]; txt = (START[d] || 'nastartovala – ' + d) + budil(o.budil); cls = d === 'hlidac' || d === 'zamrznuti' ? 'bad' : 'ok';
      if (/SPANEK/.test(t)) { txt += ' → hned zase usnula (vypínač čten jako VYP)'; cls = 'warn'; } }
    else if (co === 'USB') { txt = /pripojeno/.test(t) ? 'USB připojeno' : 'USB odpojeno (jede z baterky)'; }
    else if (co === 'hlidac') txt = 'hlídač zapnut (jede bez USB)';
    const det = [cas, o.bat ? 'baterka ' + (+o.bat).toFixed(2).replace('.', ',') + ' V' : '', o.usb === '1' ? 'USB' : o.usb === '0' ? 'bez USB' : '', vyp ? 'vypínač ' + vyp : '', o.tl === '1' ? 'tlačítko držené' : ''].filter(Boolean).join(' · ');
    return `<li>${chip(cls, txt)} <span class="hw-n">${det}</span></li>`; }
  function denik(el, l) { if (!el) return; const t = l.replace(/^J\s*/, '');
    if (t === 'konec') { el.dataset.sber = ''; if (!el.querySelector('li')) el.innerHTML = '<p class="hw-n">Deník je prázdný.</p>'; return; }
    if (t === 'smazano') { el.innerHTML = '<p class="hw-n">Deník smazán.</p>'; return; }
    if (!el.dataset.sber) { el.dataset.sber = '1'; el.innerHTML = '<p class="hw-n">Nejnovější dole. Časy jsou od posledního startu desky.</p><ol class="hw-denik"></ol>'; }
    if (t === '(prazdny)') return; el.querySelector('ol').insertAdjacentHTML('beforeend', denikRadek(t)); }
  window.HWPANEL = { render, kv, bat, denik };
})();
