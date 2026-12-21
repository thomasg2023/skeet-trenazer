/* Knihovna tréninků – společná data pro index.html (knihovna) a pro VR stránky (pravidla, START).
   kniha: id (unikátní), n (název), s (podtitul), url (stránka#disciplína), pol (police), barva, pravidla (pole odstavců) */
(function(){
const P = {
  skeet: ['8 stanovišť v půlkruhu, dvě vrhačky: Vysoká věž (vlevo) a Nízká věž (vpravo). Terče letí napříč před tebou.',
          'Položka ISSF = 25 terčů: jednotlivé terče i dvojice v pevném pořadí stanovišť. Na každý terč 1 rána.',
          'Výchozí postoj ISSF: pažba pod loktem (u boku), zbraň nasadíš až po vyletění terče. Terč letí s prodlevou 0–3 s.',
          'Zásah se počítá, jen když terč trefíš v povoleném prostoru (do hranice před stanovištěm 8).'],
  skeetCv: ['Volné cvičení: vybíráš stanoviště a druh terče (Vysoká, Nízká, Dvojice, Nástřel) a opakuješ, dokud to nesedí.',
          'Na tabuli vidíš, kam rána šla vůči terči – o kolik před/za a nad/pod. Předstih dolaď podle ní.',
          'Doporučení: začni stanovištěm 1 a 7 (terč letí k tobě / od tebe), pak 4 (největší předstih).'],
  lovkolo: ['Lovecké kolo na skeetovém střelišti: 7 stanovišť, terče jednotlivě i ve dvojicích.',
          'Na každý terč máš 2 rány – druhá je oprava, když první mine.',
          'Výchozí postoj může být s nasazenou zbraní, prodleva terče je krátká.'],
  ot: ['Olympijský trap: 15 vrhaček v zákopu před tebou (3 na každé z 5 stanovišť). Terč odlétá od tebe do neznámého směru, až 15 m nad zemí.',
       'Položka 25: střídáš 5 stanovišť po každém terči. Na terč máš 2 rány.',
       'Zbraň nasazená předem, terč na povel „Pull“ – okamžitě.'],
  at: ['Automatický trap: jedna kývající vrhačka – terč letí pokaždé jiným směrem v rozmezí asi 45°.',
       'Položka 25: 5 stanovišť × 5 terčů, na terč 2 rány.'],
  ata: ['Americký trap (ATA): jedna vrhačka 16 yardů před tebou, terč odlétá v rozptylu asi 34°.',
        'Položka 25: 5 stanovišť × 5 terčů, na terč jen 1 rána.'],
  dtl: ['Down the Line (britský trap): jedna vrhačka, terč odlétá v rozptylu.',
        'Položka 25: 5 stanovišť × 5 terčů. Druhá rána se počítá za méně bodů (3 / 2 body).'],
  ut: ['Univerzální trap: 5 vrhaček v zákopu, směry terčů se mění.',
       'Položka 25: střídáš stanoviště, na terč 2 rány.'],
  dtrap: ['Double trap: dva terče současně ze zákopu, oba odlétají od tebe.',
          'Položka 25 dvojic: na každou dvojici 2 rány – jedna na každý terč.'],
  trapCv: ['Volné cvičení: vybereš druh trapu a opakuješ terče, jak chceš. Na tabuli vidíš, kam rána šla.',
           'Klíč u trapu: rychlé, ale klidné nasazení na odlétající terč – nečekej, až terč „usedne“.'],
  compak: ['Compak sporting: 5 stanovišť, 6 vrhaček s různými terči (zajíc po zemi, vysoký, křížící, přilétající).',
           'Položka 25: na každém stanovišti 5 terčů podle menu, jednotlivě i ve dvojicích.'],
  parkur: ['Parkur v lese: 5 stanovišť na lesní cestě, na každém dvě skryté vrhačky A a B.',
           'Položka 25: na stanovišti A, B, jeden náhodný a dvojice současně (A+B).'],
  lov: ['Lovecký trénink: terče napodobují pohyb zvěře – bažanti vylétají z kukuřice, holubi táhnou nad hlavou.',
        'Na terč 2 rány. Hodnotí se zásahy, ne styl.'],
  prisery: ['Pro zábavu: místo terčů létají příšery. Ideální pro děti a pro zahřátí.'],
  // kulové
  mirena: ['Mířená střelba: klid, stabilita, plynulý stisk spouště. Nespěchej – každá rána se počítá.',
           'Desítky se počítají podle zásahu do kruhů terče. Po položce vidíš rozbor ran a deník.'],
  drily: ['Drily na čas: časomíra začne na signál (pípnutí), čas končí poslední ranou.',
          'Hit factor = body ÷ čas. Rychlost bez zásahů nepomůže – A zóna 5 bodů, C 3, D 1, minutí −10.'],
  bill: ['Bill drill: 6 ran do jednoho terče na 7 m co nejrychleji. Cíl: všech 6 v A zóně pod 2,5 s.'],
  elpres: ['El Presidente: 3 terče na 10 m, začínáš zády k nim. Na signál otočka, 2 rány do každého terče, přebití, znovu 2 do každého.'],
  ipsc: ['IPSC: pohyb mezi pozicemi, více terčů, bodování hit factor (body ÷ čas).',
         'Papírové terče 2 rány, ocelové poppery musí spadnout. Bílé terče (nevinné) nestřílej – penalizace.'],
  idpa: ['IDPA: střelba z krytu, minimum odhalení. Časová penalizace za minuté body a za střelbu mimo kryt.'],
  takt: ['Taktická střelba: živé postavy – hrozby (se zbraní) a civilisté. Hrozbu neutralizuj, civilistu nestřílej.',
         'Postavy reagují na výstřely: hrozby hledají kryt nebo klekají, civilisté utíkají. Postupuj, kryj se, kontroluj rohy.',
         'U víceúrovňových míst se po vyčištění rozsvítí zelený východ – projdi do další úrovně.'],
  rukojmi: ['Rukojmí: útočník se kryje za rukojmím a míří mu na hlavu. Střílej jen tam, kde netrefíš rukojmí – nejlépe hlava útočníka.'],
  noc: ['Noční dům: tma, máš svítilnu pod hlavní. Svítíš tam, kam míříš – rozhoduj, než vystřelíš.'],
  editor: ['Stavíš z kostek 0,5 m jako v Minecraftu – zdi, kryty, bedny – a rozmístíš hrozby, civilisty, terče a start. Můžeš začít v existujícím prostoru (dům, metro, supermarket…) a rozšířit ho.',
            'V brýlích: míříš zbraní, spoušť = postavit, spoušť druhého ovladače = smazat, grip = otočit, X = další předmět, Y = paleta a nabídka (HRÁT, základ, nová situace).',
            'Na počítači: klik = postavit, X = smazat, 1–9 = předmět, R = otočit, P = hrát. Situaci můžeš poslat jako kód a kamarád si ji vloží.'],
  moje: ['Tvoje vlastní situace z editoru. Hrozby zneškodni, civilisty nestřílej. Upravit ji můžeš v Editoru situací (tlačítko STAVĚT v nabídce).'],
  // střelnice (ostrá střelba se spouští, bez brýlí)
  strel: ['Ostrá střelba na skutečné střelnici, bez brýlí. Spoušť na zbrani v režimu STŘELNICE (podrž tlačítko 5 s).',
          'Otevře se záznam – připoj spoušť, program se nastaví sám, dej START a telefon do kapsy. Po položce STOP a uvidíš rozbor pohybu.']
};
const B = 'brokovnice.html#', K = 'kulove.html#', Z = 'zaznam.html#program=';
const OBLASTI = [
  { id:'brok', n:'Brokové zbraně', s:'pohyb – švih, předstih, dotažení', police:[
    { n:'Skeet', knihy:[
      { id:'skeet-zavod', n:'Skeet', s:'závod · položka 25 ISSF', url:B+'skeet~zavod', barva:'#8c2f23', pr:'skeet' },
      { id:'skeet-cviceni', n:'Skeet', s:'cvičení · stanoviště a terče volně', url:B+'skeet~volny', barva:'#b5553a', pr:'skeetCv' },
      { id:'lovecke-kolo', n:'Lovecké kolo', s:'skeet · 2 rány na terč', url:B+'skeet~lovkolo', barva:'#6d4a2a', pr:'lovkolo' } ]},
    { n:'Trap', knihy:[
      { id:'trap-ot-zavod', n:'Trap olympijský', s:'závod · 15 vrhaček', url:B+'trap-olympijsky~zavod', barva:'#1f4e5f', pr:'ot' },
      { id:'trap-ata-zavod', n:'Trap americký', s:'závod · 5 × 5, jedna rána', url:B+'trap-americky~zavod', barva:'#2f3f73', pr:'ata' },
      { id:'trap-at-zavod', n:'Trap automatický', s:'závod · kývající vrhačka', url:B+'trap-automaticky~zavod', barva:'#2b6a6a', pr:'at' },
      { id:'trap-dtl-zavod', n:'DTL', s:'závod · Down the Line', url:B+'trap-dtl~zavod', barva:'#3b5a3a', pr:'dtl' },
      { id:'trap-ut-zavod', n:'Trap univerzální', s:'závod · 5 vrhaček', url:B+'trap-univerzalni~zavod', barva:'#41535e', pr:'ut' },
      { id:'double-trap', n:'Double trap', s:'závod · dvojice', url:B+'trap-olympijsky~dtrap', barva:'#5a3550', pr:'dtrap' },
      { id:'trap-cviceni', n:'Trap', s:'cvičení · volně', url:B+'trap-olympijsky~volny', barva:'#4d7d8c', pr:'trapCv' } ]},
    { n:'Sporting a lov', knihy:[
      { id:'compak', n:'Compak sporting', s:'5 stanovišť, 6 vrhaček', url:B+'compak~zavod', barva:'#7a5b1e', pr:'compak' },
      { id:'parkur', n:'Parkur v lese', s:'skryté vrhačky', url:B+'parkur~zavod', barva:'#3f5f2a', pr:'parkur' },
      { id:'bazanti', n:'Bažantí naháňka', s:'lov', url:B+'bazanti', barva:'#80612f', pr:'lov' },
      { id:'holubi', n:'Tah holubů', s:'lov', url:B+'holubi', barva:'#5d6b74', pr:'lov' },
      { id:'prisery', n:'Létající příšery', s:'pro zábavu', url:B+'prisery', barva:'#6b3fa0', pr:'prisery' } ]} ]},
  { id:'kul', n:'Kulové zbraně', s:'okamžik výstřelu – klid, stisk, rychlost, rozhodování', police:[
    { n:'Mířená střelba', knihy:[
      { id:'p25', n:'Pistole', s:'přesná střelba 25 m', url:K+'p25', barva:'#2d4a6e', pr:'mirena' },
      { id:'p10', n:'Pistole 10 m', s:'nácvik spouště', url:K+'p10', barva:'#3a5d85', pr:'mirena' },
      { id:'r50', n:'Puška 50 m', s:'mířidla', url:K+'r50', barva:'#4a5a2e', pr:'mirena' },
      { id:'r100', n:'Puška', s:'boční vítr', url:K+'r100', barva:'#5f6d3a', pr:'mirena' },
      { id:'biatlon', n:'Biatlon', s:'50 m', url:K+'biatlon', barva:'#2e6d78', pr:'mirena' },
      { id:'prs', n:'Ocel 100–300 m', s:'PRS', url:K+'prs', barva:'#5a4a3a', pr:'mirena' } ]},
    { n:'Drily a rychlost', knihy:[
      { id:'bill', n:'Bill drill', s:'6 ran na 7 m', url:K+'bill', barva:'#8a3b2e', pr:'bill' },
      { id:'dvojice3', n:'Dvojice', s:'3, 7 a 15 m', url:K+'dvojice3', barva:'#9a5a2e', pr:'drily' },
      { id:'mozambik', n:'Mozambik', s:'2 do těla, 1 do hlavy', url:K+'mozambik', barva:'#7a2e3a', pr:'drily' },
      { id:'fast', n:'F.A.S.T.', s:'test dovednosti', url:K+'fast', barva:'#a0662a', pr:'drily' },
      { id:'plates', n:'Plate rack', s:'6 plechů', url:K+'plates', barva:'#6e6e6e', pr:'drily' },
      { id:'dot', n:'Dot torture', s:'přesnost bez spěchu', url:K+'dot', barva:'#4b4b6e', pr:'drily' },
      { id:'steel5', n:'Steel Challenge', s:'5 plechů', url:K+'steel5', barva:'#5e5e5e', pr:'drily' },
      { id:'smoke', n:'Smoke & Hope', s:'steel', url:K+'smoke', barva:'#6a5040', pr:'drily' },
      { id:'accel', n:'Accelerator', s:'steel', url:K+'accel', barva:'#585048', pr:'drily' } ]},
    { n:'IPSC a IDPA', knihy:[
      { id:'classic', n:'IPSC Klasika', s:'8 cílů', url:K+'classic', barva:'#b0402a', pr:'ipsc' },
      { id:'elpres', n:'El Presidente', s:'otočka, přebití', url:K+'elpres', barva:'#8f3a26', pr:'elpres' },
      { id:'move', n:'IPSC pohybová', s:'3 boxy', url:K+'move', barva:'#a5512c', pr:'ipsc' },
      { id:'mover', n:'Pohyblivý terč', s:'IPSC', url:K+'mover', barva:'#9a6a2c', pr:'ipsc' },
      { id:'dropturn', n:'Popper a drop-turner', s:'IPSC', url:K+'dropturn', barva:'#7d4a2c', pr:'ipsc' },
      { id:'swinger', n:'Kyvadlo za nevinným', s:'IPSC', url:K+'swinger', barva:'#6d3a3a', pr:'ipsc' },
      { id:'idpa1', n:'IDPA', s:'3 terče na 5 m', url:K+'idpa1', barva:'#3a4f3a', pr:'idpa' },
      { id:'idpa2', n:'IDPA', s:'za krytem', url:K+'idpa2', barva:'#4a5f3a', pr:'idpa' } ]},
    { n:'Taktická střelba', knihy:[
      { id:'dum', n:'Dům', s:'3 místnosti', url:K+'dum', barva:'#3b3f47', pr:'takt' },
      { id:'roh', n:'Chodba a roh', s:'CQB', url:K+'roh', barva:'#45403b', pr:'takt' },
      { id:'auto', n:'Ulice', s:'kryt za autem', url:K+'auto', barva:'#4a4f58', pr:'takt' },
      { id:'noc', n:'Noční dům', s:'se svítilnou', url:K+'noc', barva:'#1e2433', pr:'noc' },
      { id:'rukojmi', n:'Rukojmí', s:'útočník za rukojmím', url:K+'rukojmi', barva:'#5a2a2a', pr:'rukojmi' },
      { id:'market', n:'Supermarket', s:'3 úrovně', url:K+'market', barva:'#2f6b4a', pr:'takt' },
      { id:'oc', n:'Obchodní centrum', s:'pasáž', url:K+'oc', barva:'#3f5a6b', pr:'takt' },
      { id:'stanice', n:'Metro', s:'celá stanice · 2 úrovně', url:K+'stanice', barva:'#6b5a2f', pr:'takt' },
      { id:'metro', n:'Metro', s:'nástupiště', url:K+'metro', barva:'#5e5030', pr:'takt' },
      { id:'chodby', n:'Metro', s:'chodby', url:K+'chodby', barva:'#57492e', pr:'takt' },
      { id:'bus', n:'Autobus', s:'úzký prostor', url:K+'bus', barva:'#7a6a2a', pr:'takt' },
      { id:'trosky', n:'Postapo', s:'vrakoviště', url:K+'trosky', barva:'#5b4636', pr:'takt' } ]},
    { n:'Moje situace', moje:true, knihy:[
      { id:'editor', n:'Editor situací', s:'stavíš z kostek · Minecraft', url:K+'editor', barva:'#2f6d5a', pr:'editor' } ]} ]},
  { id:'strel', n:'Na střelnici', s:'ostrá střelba se spouští, bez brýlí – rozbor pohybu', police:[
    { n:'Brokovnice', knihy:[
      { id:'s-skeet', n:'Skeet 25', s:'záznam po stanovištích', url:Z+'2', barva:'#6e5a46', pr:'strel' },
      { id:'s-skeet1', n:'Skeet', s:'volně – jednotlivé', url:Z+'0', barva:'#7d6650', pr:'strel' },
      { id:'s-lov', n:'Lovecké kolo', s:'záznam', url:Z+'3', barva:'#5d4a38', pr:'strel' },
      { id:'s-ot', n:'Olympijský trap 25', s:'záznam', url:Z+'5', barva:'#4a5a62', pr:'strel' },
      { id:'s-ata', n:'Americký trap 25', s:'záznam', url:Z+'4', barva:'#4a5070', pr:'strel' },
      { id:'s-trap', n:'Trap', s:'volně', url:Z+'8', barva:'#56666e', pr:'strel' } ]},
    { n:'Kulová zbraň', knihy:[
      { id:'s-pist', n:'Pistole', s:'chvění, cuknutí, splity', url:Z+'10', barva:'#3e4a5e', pr:'strel' },
      { id:'s-puska', n:'Puška', s:'chvění a cuknutí', url:Z+'11', barva:'#4a5440', pr:'strel' },
      { id:'s-pdw', n:'PDW / samopal', s:'dávky, kadence', url:Z+'12', barva:'#4e4040', pr:'strel' } ]} ]}
];
// v aplikaci zdarma (ostatní v plné verzi)
const ZDARMA = ['skeet-cviceni', 'p25', 'classic'];
// vlastní situace z editoru (cqb-situace) jako knihy na polici Moje situace
try { const D = JSON.parse(localStorage.getItem('cqb-situace') || 'null'), pol = OBLASTI[1].police.find(p => p.moje), ZN = {dum:'dům',roh:'chodba',auto:'ulice',trosky:'postapo',market:'supermarket',oc:'OC',chodby:'metro',metro:'metro',bus:'autobus'};
  if (D && Array.isArray(D.list) && pol) D.list.slice().sort((a, b) => (b.datum || 0) - (a.datum || 0)).forEach((m, i) => pol.knihy.push({ id:'sit-' + m.id, n:m.jm || 'Situace', s:(ZN[m.zaklad] || 'vlastní prostor') + ' · ' + ((n) => n + (n === 1 ? ' hrozba' : n >= 2 && n <= 4 ? ' hrozby' : ' hrozeb'))((m.p || []).filter(p => p[0] === 'hrozba').length), url:K + 'sit-' + m.id, barva:['#3d5a4a','#4a4f6b','#6b4a3d','#3d566b'][i % 4], pr:'moje' })); } catch (e) {}
const VSE = []; OBLASTI.forEach(o => o.police.forEach(p => p.knihy.forEach(k => { k.oblast = o.id; k.police = p.n; k.pravidla = P[k.pr] || []; k.zdarma = ZDARMA.includes(k.id); VSE.push(k); })));
function lsGet(k, d){ try { const v = localStorage.getItem(k); return v == null ? d : JSON.parse(v); } catch (e) { return d; } }
function lsSet(k, v){ try { localStorage.setItem(k, JSON.stringify(v)); } catch (e) {} }
const KNIHOVNA = {
  OBLASTI, VSE, ZDARMA,
  najdi: id => VSE.find(k => k.id === id) || null,
  // plná verze: zatím vývojový přepínač (v aplikaci ho nahradí nákup)
  plna: () => lsGet('knihovna-plna', true),
  setPlna: v => lsSet('knihovna-plna', !!v),
  smi: k => k && (k.zdarma || KNIHOVNA.plna()),
  posledni: () => lsGet('knihovna-posledni', []),
  zapisPosledni: id => { const a = KNIHOVNA.posledni().filter(x => x !== id); a.unshift(id); lsSet('knihovna-posledni', a.slice(0, 6)); },
  // URL knihy: ?kniha=<id> → VR stránka ukáže velký START a pravidla
  url: k => { const [str, h] = k.url.split('#'); return str + '?kniha=' + encodeURIComponent(k.id) + (h ? '#' + h : ''); },
  vstup: () => (lsGet('pruvodce-volby', {}) || {}).vstup || null,
  setVstup: v => { const o = lsGet('pruvodce-volby', {}) || {}; o.vstup = v; lsSet('pruvodce-volby', o); }
};
// sdílení situace odkazem: celá situace zabalená (deflate + base64url) v adrese – bez serveru
const b64u = u8 => { let s = ''; for (let i = 0; i < u8.length; i += 0x8000) s += String.fromCharCode.apply(null, u8.subarray(i, i + 0x8000)); return btoa(s).replace(/\+/g, '-').replace(/\//g, '_').replace(/=+$/, ''); };
const ub64 = t => { t = t.replace(/-/g, '+').replace(/_/g, '/'); while (t.length % 4) t += '='; const s = atob(t), u = new Uint8Array(s.length); for (let i = 0; i < s.length; i++) u[i] = s.charCodeAt(i); return u; };
async function proud(u8, T){ return new Uint8Array(await new Response(new Blob([u8]).stream().pipeThrough(new T('deflate-raw'))).arrayBuffer()); }
KNIHOVNA.sitKod = async m => { const c = Object.assign({}, m); delete c.dalsi; const u = new TextEncoder().encode(JSON.stringify(c));
  if (typeof CompressionStream !== 'undefined') { try { return 'z' + b64u(await proud(u, CompressionStream)); } catch (e) {} } return 'j' + b64u(u); };
KNIHOVNA.sitZKodu = async k => { k = String(k || '').trim(); const i = k.indexOf('sitkod='); if (i >= 0) k = k.slice(i + 7); let u = ub64(k.slice(1));
  if (k[0] === 'z') u = await proud(u, DecompressionStream); const m = JSON.parse(new TextDecoder().decode(u)); if (!Array.isArray(m.b) || !Array.isArray(m.p)) throw new Error('kód'); return m; };
KNIHOVNA.sitOdkaz = async m => new URL('kulove.html#sitkod=' + await KNIHOVNA.sitKod(m), location.href).href;
// uložit cizí situaci (z odkazu) – stejná se znovu nepřidá
KNIHOVNA.sitPrijmi = m => { const D = lsGet('cqb-situace', { akt: null, list: [] }); const pod = D.list.find(x => x.jm === m.jm && JSON.stringify(x.b) === JSON.stringify(m.b) && JSON.stringify(x.p) === JSON.stringify(m.p));
  if (pod) return pod; const n = Object.assign({}, m, { id: 's' + Date.now().toString(36), datum: Date.now() }); D.list.push(n); D.akt = n.id; lsSet('cqb-situace', D); return n; };
// záloha všeho, co si trenažér pamatuje (situace, kalibrace, zbraně, nastavení) do souboru a zpět
KNIHOVNA.zaloha = () => { const o = {}; try { for (let i = 0; i < localStorage.length; i++) { const k = localStorage.key(i); o[k] = localStorage.getItem(k); } } catch (e) {} return { app: 'skeet-trenazer', verze: 1, datum: new Date().toISOString(), data: o }; };
KNIHOVNA.obnov = (z, jenSituace) => { if (!z || z.app !== 'skeet-trenazer' || !z.data) throw new Error('soubor');
  let n = 0; for (const [k, v] of Object.entries(z.data)) { if (jenSituace && k !== 'cqb-situace') continue;
    if (k === 'cqb-situace') { try { const ci = JSON.parse(v); (ci.list || []).forEach(m => { KNIHOVNA.sitPrijmi(m); n++; }); } catch (e) {} continue; }
    try { localStorage.setItem(k, v); n++; } catch (e) {} } return n; };
window.KNIHOVNA = KNIHOVNA;

/* ---- na VR stránce: obrazovka knihy (START, pravidla, zpět do knihovny) ---- */
const q = new URLSearchParams(location.search), kid = q.get('kniha');
if (!kid || !/brokovnice|kulove|strelnice|zaznam/.test(location.pathname)) return;
const kn = KNIHOVNA.najdi(kid); if (!kn) return;
function obrazovka(){
  if (document.getElementById('knihaOv')) return;
  const css = document.createElement('style');
  css.textContent = `#knihaOv{position:fixed;inset:0;z-index:9999;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:18px;padding:24px max(16px,env(safe-area-inset-left,0px));background:radial-gradient(120% 90% at 50% 20%,${kn.barva} 0%,#14110e 70%);color:#f3ead9;font-family:'Barlow Condensed','IBM Plex Sans',system-ui,sans-serif;text-align:center}
  #knihaOv[hidden]{display:none!important}
  #knihaOv .kk{font:600 14px/1 'IBM Plex Mono',monospace;letter-spacing:.18em;text-transform:uppercase;opacity:.75}
  #knihaOv h1{margin:0;font:700 clamp(40px,9vw,84px)/.95 'Barlow Condensed',system-ui,sans-serif;text-transform:uppercase;letter-spacing:.01em;text-wrap:balance}
  #knihaOv .ss{font:500 18px/1.3 'IBM Plex Sans',system-ui,sans-serif;opacity:.85}
  #knihaOv .go{margin-top:10px;min-width:min(560px,92vw);padding:28px 24px;border:0;border-radius:20px;background:#f3ead9;color:#14110e;font:700 44px/1 'Barlow Condensed',system-ui,sans-serif;letter-spacing:.06em;cursor:pointer;box-shadow:0 10px 40px rgba(0,0,0,.45)}
  #knihaOv .go:active{transform:scale(.98)}
  #knihaOv .rad{display:flex;gap:10px;flex-wrap:wrap;justify-content:center}
  #knihaOv .rad button,#knihaOv .rad a{padding:12px 18px;border-radius:12px;border:1px solid rgba(243,234,217,.35);background:rgba(0,0,0,.25);color:#f3ead9;font:600 16px 'IBM Plex Sans',system-ui,sans-serif;text-decoration:none;cursor:pointer}
  #knihaOv .pr{max-width:640px;text-align:left;font:400 16px/1.5 'IBM Plex Sans',system-ui,sans-serif;background:rgba(0,0,0,.3);border-radius:14px;padding:14px 18px}
  #knihaOv .pr p{margin:.4em 0}
  #knihaOv .tip{font:400 14px/1.4 'IBM Plex Sans',system-ui,sans-serif;opacity:.7;max-width:560px}`;
  document.head.appendChild(css);
  const vs = KNIHOVNA.vstup(), jeVR = !/zaznam/.test(location.pathname);
  const d = document.createElement('div'); d.id = 'knihaOv';
  d.innerHTML = `<span class="kk">${kn.police}</span><h1>${kn.n}</h1><span class="ss">${kn.s}</span>
    <button class="go" type="button" id="knihaGo">${jeVR ? '▶ START' : '▶ OTEVŘÍT ZÁZNAM'}</button>
    <div class="rad"><button type="button" id="knihaPr">Pravidla</button><button type="button" id="knihaNast">Nastavení disciplíny</button><a href="index.html">← Knihovna</a></div>
    <div class="pr" id="knihaPrT" hidden>${kn.pravidla.map(t => '<p>' + t + '</p>').join('')}</div>
    <span class="tip">${jeVR ? (vs === 'spoust' ? 'Střílíš spouští XIAO (režim DOMA, spárovaná s Questem). Ovladač Questu v držáku na zbrani.' : 'Střílíš spouští ovladače Questu. Ovladač v držáku na zbrani.') + ' Pravidla ve VR: tlačítko na ovladači otevře panel.' : 'Spoušť v režimu STŘELNICE – podrž tlačítko 5 s.'}</span>`;
  document.body.appendChild(d);
  document.getElementById('knihaPr').onclick = () => { const t = document.getElementById('knihaPrT'); t.hidden = !t.hidden; };
  document.getElementById('knihaNast').onclick = () => { d.hidden = true; };
  document.getElementById('knihaGo').onclick = () => { d.hidden = true; KNIHOVNA.zapisPosledni(kn.id); const b = document.getElementById('vrBtn'); if (jeVR && b) b.click(); };
}
function poKonci(){ const b = document.getElementById('vrBtn'); if (!b) return;
  // po ukončení VR zase obrazovka knihy (Znovu / Knihovna)
  let bylo = false; setInterval(() => { const v = /Ukončit|Exit|Beenden|Salir|Esci/.test(b.textContent); if (bylo && !v) { const o = document.getElementById('knihaOv'); if (o) { o.hidden = false; document.getElementById('knihaGo').textContent = '▶ ZNOVU'; } } bylo = v; }, 700); }
function init(){ obrazovka(); poKonci();
  // Quest umí navigaci ve VR: když prohlížeč nabídne sezení, vstoupit rovnou
  try { navigator.xr && navigator.xr.addEventListener('sessiongranted', () => { const b = document.getElementById('vrBtn'); const o = document.getElementById('knihaOv'); if (o) o.hidden = true; if (b) b.click(); }); } catch (e) {} }
if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', init); else init();
})();
