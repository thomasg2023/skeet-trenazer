/*  VERZE 54 (20. 12. 2026): Bluetooth do deníku – připojení, odpojení (s důvodem) a párování se zapíší do deníku (i bez kabelu,
      max. 10 za start); hláška připojeno/odpojeno až po 2,5 s ustáleného stavu (dřív se „připojeno“ spolklo a bylo slyšet jen „odpojeno“); výstřel napíše, jestli šel do Questu, a když ne, proč (režim STŘELNICE / nic nepřipojeno / jen aplikace).
    VERZE 53 (13. 12. 2026): zapojení se pozná jen jednou (první start) a uloží se – pak se při startu nehádá; deska si pamatuje i pozici pieza.
      Znovu zjistit: Servis → Zapojení automaticky.
    VERZE 52 (13. 12. 2026): OPRAVA „po zapnutí hned zase usne“ – samokontrola měřila piny moc rychle, piezo se jevilo jako zkrat
      na GND a deska občas zvolila zapojení 1 (vypínač pak čten na špatném pinu); zapojení 2 je teď výchozí, vypínač v zapojení 2
      vždy spíná na zem; hlas je ve výchozím stavu zapnutý.
    VERZE 51 (13. 12. 2026): OPRAVA „s USB mrtvá“ – při startu s vypínačem na VYP deska usnula dřív, než uviděla napětí USB,
      a USB ji pak už neprobudilo. Teď na USB čeká 0,5 s a s USB zůstane vzhůru.
    VERZE 50 (13. 12. 2026): pojistka i pro Bluetooth – když telefon přestane přebírat data, další 2 s se nečeká (dřív každý řádek až 2 s).
    VERZE 49 (13. 12. 2026): OPRAVA „po vytažení USB deska umře“ – výstup do USB se bez napětí na USB hned zahodí (dřív čekal
      až 1,5 s na každý řádek, při posílání záznamů minuty, a deska mezitím nereagovala); přenos záznamu se po vytažení kabelu ukončí.
    VERZE 48 (13. 12. 2026): příkaz hwzive – dokud je v aplikaci otevřený Servis, panel „Co spoušť vidí“ se živě mění i přes Bluetooth.
    VERZE 47 (13. 12. 2026): zvuk připojení/odpojení Bluetooth nejvýš jednou za 20 s (dva telefony se střídaly → pípalo dokola).
    VERZE 46 (13. 12. 2026): z každého spánku probudí tlačítko I přepnutí vypínače; deník uspání/startů (příkaz denik);
      hlídač se zapne i když deska nastartovala na USB a USB pak zmizí; když se USB vrátí těsně před usnutím → restart
      místo spánku (jinak by deska spala a USB by ji neprobudilo); oprava přetečení resetDuvod.
    VERZE 45 (12. 12. 2026): hlídač (watchdog) zase zapnutý; na baterce každých 5 s krátce mrkne zeleně (je vidět, že běží).
    VERZE 44 (11. 12. 2026): piezo může být v zapojení 2 i na D2 (+) a D3 (−) – samokontrola to pozná sama.
      Hlídač je pořád vypnutý a po startu je bílé bliknutí (jako ve verzi 43).
    VERZE 43 (8. 12. 2026): hlídač (watchdog) vypnutý (podezření na nestartování na baterce), po startu krátké bílé bliknutí,
      ve stavu i napětí baterky (batv=).
    VERZE 42 (8. 12. 2026): stisk tlačítka se už neztrácí – hlášení změn (řádek H, E TLACITKO) jde do Bluetooth jen při
      otevřeném panelu „Co spoušť vidí“ (2 min po příkazu diag) a s krátkým limitem; krátký stisk stačí 20 ms.
    VERZE 41 (8. 12. 2026): stisk tlačítka krátce pípne (a pošle „E TLACITKO stisk“) – je hned slyšet, že tlačítko funguje;
      tlačítko na D9–D10 funguje v obou zapojeních (v zapojení 1 jako záloha k D2).
    VERZE 40 (8. 12. 2026): ZAPOJENÍ 2 – tlačítko přesunuto na D9–D10 (D2–D3 volné); piezo D1–D0, vypínač D4–D5, spínač spouště D7–D8.
    VERZE 39 (8. 12. 2026): OPRAVA PÁDU 10 s PO STARTU (verze 37 a 38): zápis do registru napájení GPREGRET2 se při běžícím
      Bluetooth (SoftDevice) smí jen přes sd_power_gpregret_clr – přímý zápis desku shodil, USB port zmizel.
    VERZE 38 (8. 12. 2026): akcelerometr se hledá jen na vnitřní sběrnici Wire1 – vnější Wire je na D4/D5, kde je v zapojení 2
      vypínač a jeho zem (Wire.begin je přepínal na I2C a sepnutý vypínač zkratoval SDA se SCL → mohlo se zaseknout).
    VERZE 37 (8. 12. 2026): ROBUSTNOST – výpis do USB nikdy neblokuje (otevřený port, který nikdo nečte, dřív desku zasekl),
      hlídač (watchdog) 10 s na baterce, pojistka proti zacyklení startu (3× hlídač → nouzový start bez samokontroly),
      samoléčba akcelerometru (přestane-li odpovídat, znovu se nastartuje), hlášení do Bluetooth neblokuje déle než ~150 ms,
      typ vypínače se do paměti zapisuje nejvýš 1× za 30 s, stav ukazuje důvod posledního restartu (reset=…).
    VERZE 36 (8. 12. 2026): s kabelem USB se vypínačem neuspí (Servis ji vždy uvidí; VYP = červené bliknutí každé 2 s),
      po startu LED: vypínač ZAP = 2× zeleně, VYP na baterce = 3× červeně a spánek; záložní vypínač D4–D5 i v zapojení 1
      (probudí a drží zapnutou i desku zapojenou po novu, když samokontrola zapojení netrefí).
    VERZE 35 (8. 12. 2026): oprava samokontroly – měření pieza cyklovým čítačem (34 vypínala přerušení a micros() stál → mohla vytuhnout),
      když zapojení nejde poznat, použije se naposledy zjištěné.
    VERZE 34 (8. 12. 2026): SAMOKONTROLA – po startu změří piny (volné / GND / 3V3, spojené dvojice, piezo podle kapacity),
      sama pozná zapojení 1 nebo 2 (zapojeni auto|1|2), nikdy nebudí zemnicí pin spojený s 3V3, příkaz „diag“ → řádek H …,
      změna tlačítka / vypínače / spínače spouště se hned hlásí řádkem H (web „Co spoušť vidí“).
    VERZE 33 (8. 12. 2026): ZAPOJENÍ 2 – každý díl na svých dvou pinech (druhý pin = zem, výstup LOW), příkaz „zapojeni 1|2“;
      spínač pod spouští (volitelný, konektor): přesný výstřel do VR i do záznamu, piny „piny“ ho ukazují.
    VERZE 32 (7. 12. 2026): programy 10 pistole, 11 puška, 12 PDW/samopal (např. H&K MP5) pro záznam kulových zbraní na střelnici;
      až 20 ran v jednom záznamu (rezerva hlavičky), u PDW min. odstup ran 60 ms (dávka do ~1000 ran/min), kulové programy bez hlasového hodnocení švihu.

  Skeet Trigger – XIAO nRF52840 Sense
  Výstřel = ráz úderníku (akcelerometr) A ZÁROVEŇ ostré cvaknutí (mikrofon)
  v časovém okně SOUBEH_MS. Do Questu se pošle stisk klávesy "F"
  jako Bluetooth klávesnice "Skeet Trigger".

  VERZE 31: tlačítko trvale na GND (zkrat, přimáčknuté) se ignoruje – dřív spoušť každých 5 s měnila režim a restartovala.
  VERZE 31: VYPÍNAČ SE ZAPOJENÍ POZNÁ SÁM – funguje staré (ZAPNUTO = 3V3, VYPNUTO = GND) i nové (ZAPNUTO = GND, VYPNUTO = volný).
            D3 se přečte s pull-upem i pull-downem: volný → nové zapojení a vypnuto; tvrdě HIGH → staré zapojení a zapnuto;
            tvrdě LOW → podle zapamatovaného typu (staré = vypnuto, nové / zatím neznámé = zapnuto). Typ se uloží do /vypinac.txt.
            Doporučeno nové zapojení (bez 3V3 – přepínač při přepnutí nezkratuje napájení).
  VERZE 30: hlas XiaoVoice (Kokoro bf_emma, 16 kHz, optimalizovaný pro PT-2040PQ) – přehrávač umí 8 i 16 kHz
            (16 kHz = každý vzorek 4 periody nosné 64 kHz). Vypínač zapojený jako ve v29 (jen GND, bez 3V3).
  VERZE 29: NOVÉ ZAPOJENÍ VYPÍNAČE – bez 3V3 (přepínač při přepnutí zkratoval 3V3 na GND → pokles napětí, podezření na zaseklý
            paměťový čip). Prostřední vývod → D3, poloha ZAPNUTO → GND, druhý krajní vývod nezapojený.
            D3 = LOW → zapnuto, D3 volný (vnitřní pull-up) = HIGH → vypnuto. Ve vypnutém stavu neteče nic (přepínač rozpojený).
            Paměťový čip se před spánkem už neuspává (deep power-down) – zbytečné riziko zaseknutí, rozdíl jen jednotky µA.
  VERZE 28: hlášky Tomášovým hlasem (anglicky, 12 hlášek jako v27).
            Paměťový čip QSPI: odolnější start – až 5 pokusů (probuzení 0xAB, softwarový reset čipu 0x66/0x99, znovu probuzení),
            protože čip zůstává napájený z baterky i při vypnutí vypínačem a po uspání se někdy neozval („čip 0“).
            Příkaz „pamet_znovu“ zkusí čip nastartovat znovu bez restartu.
  VERZE 27: hlas SAM (8bit počítač, anglicky) – 12 hlášek: HOME, SHOOTING, LOADING, END LOAD, CONNECT, DISCONNECT,
            FULL BATTERY, HALF BATTERY, SHUT DOWN, CHARGING, FULL MEMORY, ERROR. Baterie jen 2 stupně (≥ 50 % plná, jinak polovina).
            „Záznam běží“ a „slabá baterie“ jen melodií. Hlas pořád volitelný (hlas 1 / aplikace), výchozí vypnutý.
  VERZE 26: všechna pípnutí v pásmu 3–5 kHz, kde je piezo PT-2040PQ nejhlasitější (rezonance 4 kHz; 2 kHz je o ~10 dB tišší).
            Rozlišení výškou a rytmem: START 3000→3600→4300 Hz, KONEC 4300→3600→3000 Hz, chyby = dlouhé 3000 Hz.
            Příkaz „piezo_test“: tóny 1000–8000 Hz po 500 Hz (každý 0,4 s, pauza 0,25 s) – nahrát telefonem a porovnat hlasitost;
            „piezo_test plynule“ = plynulý přeběh 1→8 kHz za 8 s.
  VERZE 25: MELODIE místo hlasu (hlas jde zapnout příkazem „hlas 1“ / v aplikaci, výchozí vypnutý – z pieza mu není rozumět).
            START = 3 tóny nahoru, KONEC = 3 tóny dolů, záznam běží = 1 krátké, připojeno = 2 nahoru, odpojeno = 2 dolů,
            slabá baterie = 3 hluboká pomalá, paměť plná / chyba = dlouhý hluboký tón.
            ZÁMEK PRO CIZÍ: „zamek PIN“ (4–8 číslic) zamkne spoušť – bez „odemkni PIN“ odpovídá jen na stav/odemkni (Bluetooth i USB),
            VR spoušť do Questu funguje dál.
            STŘELNICE BEZ KLÁVESNICE: v režimu střelnice se spoušť nehlásí jako Bluetooth klávesnice (iPhone pak neschová
            klávesnici na displeji a Bluefy ji najde vždy). Přepnutí doma ↔ střelnice proto spoušť restartuje. „zamek_zrusit“ (odemčená) zámek zruší. Prodejní kód odemkne vždy (zapomenutý PIN).
  VERZE 24: JEDNODUCHÉ OVLÁDÁNÍ – dva režimy DOMA / STŘELNICE, hlášky vlastním hlasem, bez vyhodnocování ran.
            Po zapnutí pípne (doma 1×, střelnice 2×) a řekne režim.
            Tlačítko: 1× = START záznamu (3 vysoká pípnutí + „start záznamu“); když už běží, jen krátce pípne + „záznam běží“
                      2× rychle = KONEC záznamu (2 dlouhá hluboká + „konec záznamu“)
                      držet 2 s = stav baterie (3/2/1 pípnutí + hlas), držet 5 s = přepnout DOMA ↔ STŘELNICE
            Vypíná se jen vypínačem. DOMA = VR spoušť do Questu + záznam cvaknutí, STŘELNICE = jen záznam ostrých ran.
            Ochrana: 0,6 s po stisku tlačítka a 0,3 s po pípnutí se nic nepočítá jako výstřel (dřív se vlastní pípnutí bralo jako rána).
            Příkaz rezim=doma / rezim=strelnice.
  VERZE 21: HLAS Z PIEZA – místo pípání česká slova (8 kHz řeč ve flash, hlasky.h; RAM jen 1 kB, přehrává PWM3).
            START/STOP: pípne a řekne „start“ / „stop“. Po zapnutí „zapnuto“ (nebo „chyba senzoru“), připojeno/odpojeno,
            dlouhý stisk = pípnutí + „baterie plná / polovina / skoro prázdná“, slabá baterie (pod 15 %, každých 10 min),
            „vybito“ a „vypínám“ před uspáním, „nabíjím“ po připojení USB, „paměť plná“.
            HODNOCENÍ KAŽDÉ RÁNY z gyroskopu (pravidla jako zaznam.html): „dobře“, „zastavil jsi“, „zpomaluješ“, „dotáhni švih“.
            Řekne se až 0,9 s po poslední ráně (dublet nepřeruší); při mluvení se nebere mikrofon (vlastní hlas není výstřel).
            Příkazy: hlas=0/1, hodnoceni=0/1, rekni=N (přehraje hlášku N, bez čísla vypíše seznam).
  VERZE 20: PŘEPÍNAČ ZAP/VYP, KTERÝ NEODPOJUJE BATERKU – nabíjení přes USB jde i ve vypnutém stavu.
            Zapojení přepínače (v29): prostřední → D3, krajní vývod v poloze ZAPNUTO → GND, druhý krajní nezapojený (3V3 se nepoužívá).
            Baterka je připájená napevno na BAT+/BAT−. VYPNUTO = deska přejde do úplného spánku (System OFF, jednotky µA),
            přepnutím na ZAPNUTO se probudí a naběhne. Bez přepínače (D3 nezapojený) běží jako dřív.
            Pípák: D1 – GND, tlačítko: D2 – GND.
            Před spánkem se vypne napájení akcelerometru a mikrofonu, sběrnice I2C a paměť QSPI (deep power-down),
            aby spoušť ve vypnutém stavu brala jen jednotky µA (dřív v ní zůstávaly zapnuté senzory a baterka se vybila).
  VERZE 19: MENŠÍ ZPOŽDĚNÍ – klávesa odchází hned při PRVNÍM signálu (režim 3 „rychlý“: ráz nebo cvaknutí),
            druhý signál jen potvrzuje (výpis E POTVRZENO / E NEPOTVRZENO, počet v „info“);
            Bluetooth interval 7,5–15 ms (dřív podle Questu až 30–50 ms), mikrofon po 4 ms blocích (dřív 16 ms),
            klávesa se pouští bez čekání (smyčka už nestojí 8 ms).
            Hra si zpoždění spouště změří sama (menu → ZMĚŘIT) a výstřel vyhodnotí v okamžiku stisku.
  VERZE 18: na USB (powerbanka, nabíječka) hlásí brýlím 100 % a stav „napájeno z USB“ (klávesa F24),
            nebliká červeně kvůli slabé baterce – baterka se při tom dál měří (příkaz „baterka“).

  KROK 8: ZÁZNAM ZE STŘELNICE (nic z VR spouště se nemění, výchozí "zaznam 0" = jako krok 7)
          - zaznam 0 = jen VR spoušť | 1 = jen záznam ze střelnice | 2 = obojí
          - gyroskop + akcelerometr + mikrofon 100× za s, stále 3 s zpětně v paměti
          - ostrá rána (velký ráz + hlasitý zvuk) → uloží se 3 s před první ranou až 1,5 s po poslední
          - záznamy jdou do 2 MB paměti na desce (QSPI), přežijí vypnutí; ~250 záznamů
          - Bluetooth UART (Nordic UART) pro aplikaci zaznam.html v iPhonu (Bluefy) / Chrome
          - programy: 0 trénink 1 terč, 1 trénink double, 2 skeet, 3 lovecké kolo,
            4 americký trap, 5 olympijský trap, 6 univerzální trap, 7 double trap, 8 trénink trap (pořadí řeší aplikace)
          - předvolby (6 pojmenovaných sad všech prahů a nastavení)
          - HID klávesy se posílají jen do Questu (ne do telefonu), takže spoušť funguje i s připojeným telefonem
          POTŘEBNÁ KNIHOVNA: "Adafruit SPIFlash" (Library Manager, nainstalovat i se závislostmi)
          Pokud by nešla přeložit, změňte níže POUZIT_QSPI na 0 → záznamy jen v RAM (3 záznamy, po vypnutí zmizí).
  KROK 7: měření baterky (napětí + %), posílá se do Questu i simulátoru; čitelné LED
  KROK 6: citlivé výchozí prahy (cvaknutí spouště naprázdno), kratší blokace 120 ms
  KROK 5: každých 5 s posílá do brýlí neviditelnou klávesu F24 – simulátor podle ní ukazuje „spoušť připojena“
  KROK 4: ráz = náhlá změna zrychlení mezi dvěma měřeními (plynulý švih se odfiltruje)
  KROK 3: + nastavení za chodu přes USB (stránka nastaveni.html v Chrome nebo Serial Monitor)
          příkazy: info | prah_g 4.5 | prah_mic 15000 | rezim 0/1/2 | soubeh 40 | blokace 250
                   ulozit | vychozi | stream 1 / stream 0
          nové v kroku 8: stav | zaznam 0/1/2 | program 0-9 | nabijeni 50/100 (mA) | usinani 0-240 (min, 0 = nikdy) | smazat_pary (zapomene Quest i telefony) | odpojit_vse | prah_rana_g 6 | prah_rana_mic 20000
                   cas <unix> | nova_polozka | zaznamy | poslat <i> | smazat_zaznamy
                   predvolby | predvolba <i> | predvolba_uloz <i> <nazev> | predvolba_smaz <i> | vychozi2
  Deska v Arduino IDE:  Seeed nRF52 Boards → "Seeed XIAO nRF52840 Sense"
  PDM.h je součástí jádra desky.
*/
#define POUZIT_QSPI 1

#include <bluefruit.h>
#include <Wire.h>
#include "hlasky.h"   // hlášky pro piezo (verze 30: XiaoVoice, 16 kHz)
#ifndef HL_VZORKOVANI
#define HL_VZORKOVANI 8000
#endif
// v27: staré názvy událostí → nové hlášky; události bez hlášky mají číslo mimo tabulku (hraje jen melodie)
#define H_DOMA H_HOME
#define H_STRELNICE H_SHOOTING
#define H_START H_LOADING
#define H_KONEC H_ENDLOAD
#define H_PRIPOJENO H_CONNECT
#define H_ODPOJENO H_DISCONNECT
#define H_BAT_PLNA H_FULLBAT
#define H_BAT_PUL H_HALFBAT
#define H_BAT_MALO H_HALFBAT
#define H_VYBITO H_SHUTDOWN
#define H_NABIJI H_CHARGING
#define H_PAMET_PLNA H_FULLMEM
#define H_CHYBA_SENZORU H_ERROR
const uint8_t H_BEZI = 251, H_SLABA = 252;
#include <PDM.h>
#include <Adafruit_LittleFS.h>
#include <InternalFileSystem.h>
#if POUZIT_QSPI
#include <Adafruit_SPIFlashBase.h>   // používá se jen přenosová vrstva QSPI, ovladač čipu je níže
#endif
using namespace Adafruit_LittleFS_Namespace;
typedef Adafruit_LittleFS_Namespace::File LfsFile;

// ---------- nastavení (měnitelné za chodu, ukládá se do paměti desky) ----------
struct Cfg { uint32_t magic; float prahG; int32_t prahMic; uint8_t rezim; uint16_t soubeh; uint16_t blokace; };
uint32_t nepotvrzeno = 0;   // rychlý režim: kolikrát přišel jen jeden signál
const Cfg VYCHOZI = { 0x534B4556, 1.5f, 3000, 3, 60, 120 };   // citlivé: stačí cvaknutí spouště naprázdno   // rezim: 0 = ráz, 1 = cvaknutí, 2 = obojí, 3 = rychlý (první z nich hned, druhý jen kontrola)
Cfg cfg = VYCHOZI;
const char* CFG_SOUBOR = "/skeet.cfg";
bool stream = false;

// rozšířené nastavení (krok 8) – zvlášť, aby staré nastavení zůstalo beze změny
struct Cfg2 { uint32_t magic; uint8_t zaznam; uint8_t program; uint8_t predvolba; uint8_t bezi; float prahRanaG; int32_t prahRanaMic; };   // bezi = START/STOP záznamu
const Cfg2 VYCHOZI2 = { 0x534B5632, 2, 0, 255, 0, 6.0f, 20000 };   // výchozí režim 2 = VR spoušť i záznam
Cfg2 cfg2 = VYCHOZI2;
#define minMezeraRan() ((uint32_t)(cfg2.program == 12 ? 60 : 150))   // v32: PDW dávka – makro, ať Arduino nevkládá deklarace funkcí před struktury
const char* CFG2_SOUBOR = "/skeet2.cfg";

struct Predvolba { char nazev[16]; Cfg c; Cfg2 c2; };
const int PREDVOLEB = 6;
Predvolba pv[PREDVOLEB];
const char* PV_SOUBOR = "/predvolby.bin";

void rana(uint32_t T);
void hlas(uint8_t idx); void hodnotRanu(uint32_t T); void hlasUspani(const char* proc);
// struktury záznamu musí být nahoře – Arduino si před první funkci vkládá vlastní deklarace funkcí
struct __attribute__((packed)) Vz { int16_t g[3]; int8_t a[3]; uint8_t mic; };            // 10 B: gyro surově, zrychlení v 1/8 g, mikrofon /128
struct __attribute__((packed)) Hlav { uint32_t magic; uint16_t idx, nVz, krok; uint8_t program, nRan; uint16_t ranaMs[4];
  uint32_t unix0, up0; uint8_t perioda; int8_t bat; uint8_t predvolba, polozka; uint8_t rez[32]; };                // 64 B
static_assert(sizeof(Vz) == 10, "Vz");
static_assert(sizeof(Hlav) == 64, "Hlav");
const uint32_t ZMAGIC = 0x315A4B53;      // "SKZ1"
const int PRE = 300, MAXV = 800, PERIODA = 10, PO_RANE_MS = 1500, MAX_RAN = 20;
const uint32_t SLOT = 8192;              // 1 záznam = 2 sektory po 4 kB
struct __attribute__((packed)) Rec { Hlav h; Vz v[MAXV]; };

// co spoušť pošle při výstřelu – nastavitelné příkazem "klavesa" (výchozí F pro simulátor)
// typ 0 = klávesa (HID kód), 1 = tlačítko myši, 2 = mediální klávesa (např. hlasitost +, spoušť fotoaparátu v telefonu)
uint8_t klTyp = 0; uint16_t klKod = 0x09; char klNazev[12] = "f";
const char* KL_SOUBOR = "/klavesa.txt";
bool klavesaNastav(String n){   // vrací false, když název nezná
  n.trim(); n.toLowerCase(); uint8_t t = 0; uint16_t k = 0;
  if (n.length() == 1 && n[0] >= 'a' && n[0] <= 'z') k = 0x04 + (n[0] - 'a');
  else if (n.length() == 1 && n[0] >= '1' && n[0] <= '9') k = 0x1E + (n[0] - '1');
  else if (n == "0") k = 0x27;
  else if (n == "mezernik" || n == "space") k = 0x2C;
  else if (n == "enter") k = 0x28;
  else if (n.length() >= 2 && n.length() <= 3 && n[0] == 'f' && n.substring(1).toInt() >= 1 && n.substring(1).toInt() <= 12) k = 0x3A + n.substring(1).toInt() - 1;
  else if (n == "mys") { t = 1; k = 1; }
  else if (n == "mys2") { t = 1; k = 2; }
  else if (n == "hlasitost+") { t = 2; k = 0x00E9; }
  else if (n == "hlasitost-") { t = 2; k = 0x00EA; }
  else return false;
  klTyp = t; klKod = k; strncpy(klNazev, n.c_str(), sizeof klNazev - 1); klNazev[sizeof klNazev - 1] = 0; return true;
}
void klavesaNacti(){ LfsFile f(InternalFS); char b[12] = {0};
  if (f.open(KL_SOUBOR, FILE_O_READ)) { int n = f.read(b, 11); f.close(); if (n > 0) { b[n] = 0; klavesaNastav(String(b)); } } }
bool klavesaUloz(){ InternalFS.remove(KL_SOUBOR); LfsFile f(InternalFS);
  if (!f.open(KL_SOUBOR, FILE_O_WRITE)) return false; f.write((const uint8_t*)klNazev, strlen(klNazev)); f.close(); return true; }

// nabíjecí proud baterky (čip BQ25101 na XIAO): P0.13 = LOW → 100 mA, odpojený pin → 50 mA
uint8_t nabMa = 100;
const char* NAB_SOUBOR = "/nabijeni.txt";
void nabijeniNastav(){
  if (nabMa >= 100) { NRF_P0->PIN_CNF[13] = 3; NRF_P0->OUTCLR = (1UL << 13); }   // výstup, LOW
  else NRF_P0->PIN_CNF[13] = 2;                                                   // vstup odpojený (výchozí stav)
}
void nabijeniNacti(){ LfsFile f(InternalFS); char b[4] = {0};
  if (f.open(NAB_SOUBOR, FILE_O_READ)) { int n = f.read(b, 3); f.close(); if (n > 0) nabMa = atoi(b) == 50 ? 50 : 100; }
  nabijeniNastav(); }
// ochrana baterky: pod 3,30 V (60 s, bez USB) a po nečinnosti se spoušť úplně vypne (System OFF);
// zapne se znovu stiskem tlačítka (krabička v5 bez vypínače), přepnutím vypínače nebo tlačítkem RESET
// v33: ZAPOJENÍ 2 = každý díl na dvou vlastních sousedních pinech, druhý pin dělá „zem“ (výstup LOW) → žádné společné GND, žádné dva dráty v jedné díře
//   1 (původní): piezo D1–GND, tlačítko D2–GND, vypínač D3 (GND nebo 3V3), spínač spouště D0–GND
//   2 (nové):    piezo D1–D0, tlačítko D2–D3, vypínač D4–D5, spínač spouště D7–D8   (GND ani 3V3 se nepoužívají, baterka na BAT+/BAT− zespodu)
uint8_t zapojeni = 1, zapRezim = 0; bool spsVidel = false; const char* ZAP_SOUBOR = "/zapojeni.txt";   // zapRezim 0 = automaticky (v34), 1/2 = vynuceno
int PIEP = D1, TLAC = D2, VYPINAC = D3, SPS = D0, VYP2 = -1, TL2 = -1;   // v41: TL2 = záložní tlačítko D9–D10 i v zapojení 1   // v36: VYP2 = záložní vstup vypínače (D4–D5) i v zapojení 1   // SPS = spínač pod spouští (volitelný, konektor na krabičce)
// v53: zapojení je natvrdo – deska ho pozná JEDNOU (první start po nahrání / po „Zapojení automaticky“) a uloží ho („2a“);
//      pak už ho při startu nehádá. Stejně si zapamatuje, kde je piezo (D1–D0 / D2–D3).
bool zapUlozeno = false; char pzUlozeno[8] = ""; const char* PZ_SOUBOR = "/piezo.txt";
void zapojeniNacti(){ LfsFile f(InternalFS); char c[3] = {0}; zapRezim = 0; zapUlozeno = false;
  if (f.open(ZAP_SOUBOR, FILE_O_READ)) { int n = f.read((uint8_t*)c, 2); f.close(); if (n >= 1 && (c[0] == '1' || c[0] == '2')) { zapRezim = c[0] - '0'; zapUlozeno = n >= 2 && c[1] == 'a'; } }
  if (zapRezim) zapojeni = zapRezim;
  LfsFile g(InternalFS); if (g.open(PZ_SOUBOR, FILE_O_READ)) { int n = g.read((uint8_t*)pzUlozeno, 7); g.close(); pzUlozeno[n > 0 ? n : 0] = 0; } }
bool zapojeniUloz(uint8_t z, bool autoZjisteno = false){ InternalFS.remove(ZAP_SOUBOR); if (!z) { InternalFS.remove(PZ_SOUBOR); return true; }
  LfsFile f(InternalFS); if (!f.open(ZAP_SOUBOR, FILE_O_WRITE)) return false; char c[2] = { char('0' + z), 'a' }; f.write((const uint8_t*)c, autoZjisteno ? 2 : 1); f.close(); return true; }
// ---------- v34: SAMOKONTROLA ZAPOJENÍ – deska si po startu změří, co má na pinech ----------
// pin: 0 volný, 1 tvrdě GND, 2 tvrdě 3V3 (zkouška vnitřním pull-up a pull-down)
// v52: 3 ms místo 0,2 ms – piezo (kondenzátor ~20 nF) se přes pull-up za 0,2 ms nestihlo nabít a pin se jevil jako „spojený s GND“
//      (odtud hláška „D0 je spojený s GND“ a hlavně chybné rozhodnutí na zapojení 1 → vypínač čten na špatném pinu)
uint8_t pinRail(int p){ pinMode(p, INPUT_PULLUP); delay(3); int u = digitalRead(p); pinMode(p, INPUT_PULLDOWN); delay(3); int d = digitalRead(p); pinMode(p, INPUT);
  return u == LOW ? 1 : d == HIGH ? 2 : 0; }
// dvojice pinů vodivě spojená (sepnutý kontakt)? b se budí jen tam, kde to nehrozí zkratem
bool pinSpojeno(int a, int b){ pinMode(b, OUTPUT); digitalWrite(b, LOW); pinMode(a, INPUT_PULLUP); delayMicroseconds(200); bool l = digitalRead(a) == LOW;
  digitalWrite(b, HIGH); pinMode(a, INPUT_PULLDOWN); delayMicroseconds(200); bool h = digitalRead(a) == HIGH; pinMode(b, INPUT); pinMode(a, INPUT); return l && h; }
// piezo = kondenzátor 10–40 nF: nabije se a měří se, jak dlouho drží HIGH přes vnitřní pull-down (~13 kΩ → stovky µs; bez pieza < 20 µs)
uint32_t piezoUs(int p, int g){ if (g >= 0) { pinMode(g, OUTPUT); digitalWrite(g, LOW); }
  // v35: měří se cyklovým čítačem DWT (64 MHz), bez vypínání přerušení – micros() tu běží jen po 1 ms a se zakázanými přerušeními stojí
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk; DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  pinMode(p, OUTPUT); digitalWrite(p, HIGH); delay(2); pinMode(p, INPUT_PULLDOWN); uint32_t c0 = DWT->CYCCNT, c = 0;
  for (uint32_t n = 0; n < 2000000UL; n++) { if (digitalRead(p) != HIGH) break; c = DWT->CYCCNT - c0; if (c > 64UL * 4000) break; }
  pinMode(p, OUTPUT); digitalWrite(p, LOW); if (g >= 0) pinMode(g, INPUT); return c / 64; }
struct HwDiag { uint8_t rail[11]; bool par910, par45, par78; uint32_t pzGnd, pzD0, pz23; char piezo[8]; String chyby, upoz; } hw;
const int HW_PINY[] = { D0, D2, D3, D4, D5, D7, D8, D9, D10 }, HW_ZEM2[] = { D0, D5, D8, D10 };   // v40: tlačítko v zapojení 2 na D9–D10
void hwZmer(){
  for (int p : HW_PINY) pinMode(p, INPUT);
  pinMode(D1, OUTPUT); digitalWrite(D1, LOW); delay(3);
  for (int i = 0; i <= 10; i++) hw.rail[i] = 0;
  for (int p : HW_PINY) hw.rail[p] = pinRail(p);   // D0..D10 = 0..10
  auto bezpecne = [](int b){ return hw.rail[b] == 0; };   // budit jen volný pin
  hw.par910 = bezpecne(D10) && hw.rail[D9] == 0 && pinSpojeno(D9, D10);
  hw.par45 = bezpecne(D5) && hw.rail[D4] == 0 && pinSpojeno(D4, D5);
  hw.par78 = bezpecne(D8) && hw.rail[D7] == 0 && pinSpojeno(D7, D8);
  hw.pzGnd = piezoUs(D1, -1);                                   // D0 volně: piezo jde přes D0? → rychlé; piezo na GND → pomalé
  hw.pzD0 = hw.rail[D0] == 2 ? 0 : piezoUs(D1, D0);              // D0 = zem
  pinMode(D0, INPUT);
  // v44: piezo může být i na D2 (+) a D3 (−) – měří se jen když jsou oba piny volné (D3 se budí LOW, na 3V3 by to byl zkrat)
  hw.pz23 = (hw.rail[D2] == 0 && hw.rail[D3] == 0) ? piezoUs(D2, D3) : 0;
  pinMode(D2, INPUT); pinMode(D3, INPUT);
  const uint32_t PZ = 40;
  if (hw.pzGnd > PZ) strcpy(hw.piezo, "D1-GND"); else if (hw.pzD0 > PZ) strcpy(hw.piezo, "D1-D0"); else if (hw.pz23 > PZ) strcpy(hw.piezo, "D2-D3"); else strcpy(hw.piezo, "nic");
  if (strcmp(hw.piezo, "nic") != 0 && strcmp(hw.piezo, pzUlozeno) != 0) {   // v53: zapamatovat, kde je piezo
    strcpy(pzUlozeno, hw.piezo); InternalFS.remove(PZ_SOUBOR); LfsFile f(InternalFS); if (f.open(PZ_SOUBOR, FILE_O_WRITE)) { f.write((const uint8_t*)pzUlozeno, strlen(pzUlozeno)); f.close(); } }
  // rozhodnutí o zapojení (jen když není vynucené)
  int z2 = (strcmp(hw.piezo, "D1-D0") == 0) + (strcmp(hw.piezo, "D2-D3") == 0) + hw.par45 + hw.par78 + hw.par910 + (hw.rail[D5] == 0 && hw.rail[D4] == 1 ? 0 : 0);
  int z1 = (strcmp(hw.piezo, "D1-GND") == 0) + (hw.rail[D3] != 0) + (hw.rail[D0] == 1);
  hw.chyby = ""; hw.upoz = "";
  if (!zapRezim) {
    uint8_t posl = 0; { LfsFile f(InternalFS); char c = 0; if (f.open("/zap_posledni.txt", FILE_O_READ)) { if (f.read((uint8_t*)&c, 1) == 1 && (c == '1' || c == '2')) posl = c - '0'; f.close(); } }
    uint8_t nove = z2 ? 2 : (z1 >= 2) ? 1 : 0;   // v52: zapojení 1 jen při jasných známkách (2+) a žádné známce zapojení 2
    if (z1 && z2) hw.chyby += "smisene_zapojeni,";
    if (nove) { zapojeni = nove; zapRezim = nove; zapUlozeno = true; zapojeniUloz(nove, true); hw.upoz += "zapojeni_ulozeno,";   // v53: uložit natrvalo
      if (nove != posl) { InternalFS.remove("/zap_posledni.txt"); LfsFile f(InternalFS); if (f.open("/zap_posledni.txt", FILE_O_WRITE)) { char c = '0' + nove; f.write((const uint8_t*)&c, 1); f.close(); } } }
    else { zapojeni = posl ? posl : 2; hw.upoz += "zapojeni_odhadnuto,"; } }   // v52: výchozí 2   // v35: nejde poznat → naposledy zjištěné
  // kontroly podle výsledného zapojení
  if (zapojeni == 2) {
    for (int p : HW_ZEM2) if (hw.rail[p] == 2) hw.chyby += "D" + String(p) + "_na_3V3,";   // zemnicí pin spojený s 3V3 – NEBUDÍ SE (zkrat)
    for (int p : HW_ZEM2) if (hw.rail[p] == 1) hw.upoz += "D" + String(p) + "_na_GND,";    // funguje, ale je to navíc
    if (hw.rail[D9] == 2) hw.chyby += "D9_na_3V3,"; if (hw.rail[D4] == 2) hw.chyby += "D4_na_3V3,"; if (hw.rail[D7] == 2) hw.chyby += "D7_na_3V3,";
    if (hw.rail[D4] == 1) hw.upoz += "vypinac_na_GND_misto_D5,"; if (hw.rail[D9] == 1) hw.upoz += "tlacitko_na_GND_nebo_stisknute,";
    if (strcmp(hw.piezo, "D1-GND") == 0) hw.upoz += "piezo_na_GND_misto_D0,";
  } else {
    if (hw.rail[D2] == 2) hw.chyby += "D2_na_3V3,"; if (hw.rail[D0] == 2) hw.chyby += "D0_na_3V3,";
    if (strcmp(hw.piezo, "D1-D0") == 0) hw.upoz += "piezo_na_D0_(zapojeni_2?),";
    if (hw.par45 || hw.par78) hw.upoz += "spojene_piny_D4-D5_nebo_D7-D8_(zapojeni_2?),";
  }
  if (strcmp(hw.piezo, "nic") == 0) hw.upoz += "piezo_nenalezeno,";
  if (hw.chyby.endsWith(",")) hw.chyby.remove(hw.chyby.length() - 1); if (hw.upoz.endsWith(",")) hw.upoz.remove(hw.upoz.length() - 1);
}
void zemPin(int p){ if (hw.rail[p] == 2) return; pinMode(p, OUTPUT); digitalWrite(p, LOW); }   // pin jako zem – v System OFF zůstane LOW; na 3V3 nikdy (zkrat)
void zapojeniNastav(){
  if (zapojeni == 2) { PIEP = D1; TLAC = D9; VYPINAC = D4; SPS = D7; zemPin(D0); zemPin(D5); zemPin(D8); zemPin(D10);
    if (strcmp(hw.piezo, "D2-D3") == 0 || (strcmp(hw.piezo, "nic") == 0 && strcmp(pzUlozeno, "D2-D3") == 0)) { PIEP = D2; zemPin(D3); pinMode(D1, OUTPUT); digitalWrite(D1, LOW); } }   // v44: piezo na D2–D3   // v40: tlačítko D9–D10
  else { PIEP = D1; TLAC = D2; VYPINAC = D3; SPS = D0;
    // v36: i v zapojení 1 se D5 a D8 udělají zemí (nic tam nemá být) a D4 hlídá jako záložní vypínač – deska zapojená po novu
    //      se tak nikdy „neuspí navždy“, i kdyby samokontrola zapojení netrefila
    if (hw.rail[D5] != 2 && hw.rail[D4] != 2) { zemPin(D5); VYP2 = D4; pinMode(D4, INPUT_PULLUP); } zemPin(D8);
    if (hw.rail[D10] != 2 && hw.rail[D9] != 2) { zemPin(D10); TL2 = D9; pinMode(D9, INPUT_PULLUP); } }
  pinMode(TLAC, INPUT_PULLUP); pinMode(SPS, INPUT_PULLUP); pinMode(PIEP, OUTPUT); digitalWrite(PIEP, LOW); }
uint8_t vypTyp = 0; const char* VYP_SOUBOR = "/vypinac.txt";   // 0 neznámé, 1 staré (3V3 = ZAP), 2 nové (GND = ZAP)
void vypTypNacti(){ LfsFile f(InternalFS); char c = 0; if (f.open(VYP_SOUBOR, FILE_O_READ)) { if (f.read((uint8_t*)&c, 1) == 1 && (c == '1' || c == '2')) vypTyp = c - '0'; f.close(); } }
void vypTypUloz(uint8_t t){ if (t == vypTyp) return; vypTyp = t; static uint32_t posl = 0; if (posl && millis() - posl < 30000) return; posl = millis(); /* v37: nezapisovat při každém zakmitnutí */ InternalFS.remove(VYP_SOUBOR); LfsFile f(InternalFS); if (f.open(VYP_SOUBOR, FILE_O_WRITE)) { char c = '0' + t; f.write((const uint8_t*)&c, 1); f.close(); } }
int vypStav(){   // 0 = tvrdě LOW, 1 = tvrdě HIGH, 2 = volný
  pinMode(VYPINAC, INPUT_PULLUP); delayMicroseconds(300); int u = digitalRead(VYPINAC);
  pinMode(VYPINAC, INPUT_PULLDOWN); delayMicroseconds(300); int d = digitalRead(VYPINAC);
  pinMode(VYPINAC, INPUT_PULLUP);
  return (u == HIGH && d == LOW) ? 2 : u; }
bool vyp2Zap(){ if (VYP2 < 0) return false; pinMode(VYP2, INPUT_PULLUP); delayMicroseconds(200); return digitalRead(VYP2) == LOW; }
bool vypinacVyp(){ if (vyp2Zap()) return false; int st = vypStav();
  if (zapojeni == 2) { vypTyp = 2; return st != 0; }   // v52: v zapojení 2 vypínač vždy spíná na zem (D5) – nic jiného nehádat
  if (st == 2) { vypTypUloz(2); return true; }    // volný = nové zapojení, VYPNUTO
  if (st == 1) { vypTypUloz(1); return false; }   // tvrdě HIGH = 3V3 = staré zapojení, ZAPNUTO
  return vypTyp == 1; }                           // GND: staré = VYPNUTO, nové/neznámé = ZAPNUTO
// v46: z JAKÉHOKOLI spánku probudí tlačítko i přepnutí vypínače (dřív podle důvodu uspání jen jedno z nich –
//      po uspání z nečinnosti nepomohl vypínač, po uspání „vypínačem“ nepomohlo tlačítko; deska pak vypadala mrtvá
//      a probudilo ji jen USB). Vypínač budí ZMĚNA stavu: sleduje se opačná úroveň, než jakou má teď.
void spanekBuzeni(){
  nrf_gpio_cfg_sense_input(g_ADigitalPinMap[TLAC], NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW);
  if (TL2 >= 0) nrf_gpio_cfg_sense_input(g_ADigitalPinMap[TL2], NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW);
  int st = vypStav(); uint32_t vp = g_ADigitalPinMap[VYPINAC];
  if (vypTyp == 1 && zapojeni != 2) {   // staré: ZAP = 3V3, VYP = GND (tvrdě buzené) / volný
    if (st == 1) nrf_gpio_cfg_sense_input(vp, NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_SENSE_LOW);
    else if (st == 0) nrf_gpio_cfg_sense_input(vp, NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_SENSE_HIGH);
    else nrf_gpio_cfg_sense_input(vp, NRF_GPIO_PIN_PULLDOWN, NRF_GPIO_PIN_SENSE_HIGH);
  } else {             // nové: ZAP = spojeno se zemí (D5 / GND), VYP = volný
    nrf_gpio_cfg_sense_input(vp, NRF_GPIO_PIN_PULLUP, st == 0 ? NRF_GPIO_PIN_SENSE_HIGH : NRF_GPIO_PIN_SENSE_LOW);
  }
  if (VYP2 >= 0) { pinMode(VYP2, INPUT_PULLUP); delayMicroseconds(200); bool zap = digitalRead(VYP2) == LOW;
    nrf_gpio_cfg_sense_input(g_ADigitalPinMap[VYP2], NRF_GPIO_PIN_PULLUP, zap ? NRF_GPIO_PIN_SENSE_HIGH : NRF_GPIO_PIN_SENSE_LOW); }
}
// ---------- v46: deník (proč deska usnula / nastartovala) – posledních ~25 řádků v paměti desky, příkaz „denik“ ----------
const char* DENIK = "/denik.txt"; uint16_t denikZapisu = 0; String stavDeniku();
void denik(const String& t){
  if (++denikZapisu > 60) return;   // pojistka proti opotřebení paměti, kdyby se něco točilo dokola
  String s = ""; bool oriz = false;
  { LfsFile f(InternalFS); if (f.open(DENIK, FILE_O_READ)) { uint32_t n = f.size(); if (n > 1400) { f.seek(n - 1000); oriz = true; }
      char b[65]; int k; while ((k = f.read(b, 64)) > 0) { b[k] = 0; s += b; } f.close(); } }
  if (oriz) { int i = s.indexOf('\n'); if (i >= 0) s = s.substring(i + 1); }
  s += t; s += '\n';
  InternalFS.remove(DENIK); LfsFile f(InternalFS); if (f.open(DENIK, FILE_O_WRITE)) { f.write((const uint8_t*)s.c_str(), s.length()); f.close(); } }
void vypinacSpanek(){   // probuzení přepínačem ze System OFF (od v46 se nepoužívá – nahrazeno spanekBuzeni)
  if (VYP2 >= 0) nrf_gpio_cfg_sense_input(g_ADigitalPinMap[VYP2], NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW);
  if (vypTyp == 1) nrf_gpio_cfg_sense_input(g_ADigitalPinMap[VYPINAC], NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_SENSE_HIGH);   // staré: čeká na 3V3
  else nrf_gpio_cfg_sense_input(g_ADigitalPinMap[VYPINAC], NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW); }             // nové: čeká na GND
uint16_t usinMin = 20; const char* USIN_SOUBOR = "/usinani.txt";
uint32_t posledniPohyb = 0; uint8_t nizkeBat = 0;
void usinNacti(){ LfsFile f(InternalFS); char b[6] = {0}; if (f.open(USIN_SOUBOR, FILE_O_READ)) { int n = f.read(b, 5); f.close(); if (n > 0) usinMin = constrain(atoi(b), 0, 240); } }
bool usinUloz(){ InternalFS.remove(USIN_SOUBOR); LfsFile f(InternalFS); if (!f.open(USIN_SOUBOR, FILE_O_WRITE)) return false; String t = String(usinMin); f.write((const uint8_t*)t.c_str(), t.length()); f.close(); return true; }
bool usbNapajeni(){ return (NRF_POWER->USBREGSTATUS & 1) != 0; }
void vsechnoVypnout();   // definice je níže (u setup), potřebuje proměnné deklarované později
void vypnoutUplne(const char* proc){
  outObe(String("E USPANI ") + proc);
  hlasUspani(proc);
  for (int i = 0; i < 3; i++) { digitalWrite(LED_RED, LOW); delay(150); digitalWrite(LED_RED, HIGH); delay(150); }
  digitalWrite(LED_BLUE, HIGH); digitalWrite(LED_GREEN, HIGH); delay(100);
  denik(String("USPANI ") + proc + stavDeniku());
  vsechnoVypnout();
  // v46: kdyby se mezitím vrátilo USB, deska by usnula a USB by ji už neprobudilo (budí jen PŘIPOJENÍ) → místo spánku restart
  if (usbNapajeni()) { denik("USPANI zruseno – vratilo se USB, restart"); NVIC_SystemReset(); }
  spanekBuzeni();
  sd_power_system_off();
  NRF_POWER->SYSTEMOFF = 1; while (1) {}
}
// Když se telefon „zapomene“ jen na jedné straně, spoušť si pamatuje starý klíč a další spojení selže.
// Při nepovedeném párování proto spoušť své páry smaže; telefon se pak napodruhé připojí načisto.
volatile bool smazatPary = false;
volatile int16_t logPripojeni = -1, logOdpojeni = -1, logParovani = -1; volatile uint8_t logDuvod = 0, logAuth = 0;
void parovaniHotovo(uint16_t conn_hdl, uint8_t auth_status){ logParovani = conn_hdl; logAuth = auth_status; }   // jen zapsat do logu – páry se samy nemažou (iPhone by pak měl staré klíče a nepřipojil by se)
bool nabijeniUloz(){ InternalFS.remove(NAB_SOUBOR); LfsFile f(InternalFS);
  if (!f.open(NAB_SOUBOR, FILE_O_WRITE)) return false; String t = String(nabMa); f.write((const uint8_t*)t.c_str(), t.length()); f.close(); return true; }
void cfgNacti(){ LfsFile f(InternalFS); Cfg c;
  if (f.open(CFG_SOUBOR, FILE_O_READ)) { if (f.read(&c, sizeof c) == sizeof c && c.magic == VYCHOZI.magic) cfg = c; f.close(); } }
bool cfgUloz(){ InternalFS.remove(CFG_SOUBOR); LfsFile f(InternalFS);
  if (!f.open(CFG_SOUBOR, FILE_O_WRITE)) return false; f.write((uint8_t*)&cfg, sizeof cfg); f.close(); return true; }
void cfg2Nacti(){ LfsFile f(InternalFS); Cfg2 c;
  if (f.open(CFG2_SOUBOR, FILE_O_READ)) { if (f.read(&c, sizeof c) == sizeof c && c.magic == VYCHOZI2.magic) cfg2 = c; f.close(); } }
bool cfg2Uloz(){ InternalFS.remove(CFG2_SOUBOR); LfsFile f(InternalFS);
  if (!f.open(CFG2_SOUBOR, FILE_O_WRITE)) return false; f.write((uint8_t*)&cfg2, sizeof cfg2); f.close(); return true; }
void pvNacti(){ memset(pv, 0, sizeof pv); LfsFile f(InternalFS);
  if (f.open(PV_SOUBOR, FILE_O_READ)) { if (f.read(pv, sizeof pv) != sizeof pv) memset(pv, 0, sizeof pv); f.close(); } }
bool pvUloz(){ InternalFS.remove(PV_SOUBOR); LfsFile f(InternalFS);
  if (!f.open(PV_SOUBOR, FILE_O_WRITE)) return false; f.write((uint8_t*)pv, sizeof pv); f.close(); return true; }

// jméno spouště: "Skeet " + vlastní jméno; výchozí "Trigger XXXX" podle čísla čipu (každý kus jiné)
char jmeno[21] = "";
char plneJmeno[32] = "";
const char* JM_SOUBOR = "/jmeno.txt";
void jmenoNacti(){
  snprintf(jmeno, sizeof jmeno, "Trigger %04X", (unsigned)(NRF_FICR->DEVICEADDR[0] & 0xFFFF));
  LfsFile f(InternalFS); char b[21] = {0};
  if (f.open(JM_SOUBOR, FILE_O_READ)) { int n = f.read(b, 20); f.close(); if (n > 0) { b[n] = 0; strncpy(jmeno, b, 20); jmeno[20] = 0; } }
  snprintf(plneJmeno, sizeof plneJmeno, "Skeet %s", jmeno);
}
bool jmenoUloz(const String& n){ InternalFS.remove(JM_SOUBOR); if (!n.length()) return true; LfsFile f(InternalFS);
  if (!f.open(JM_SOUBOR, FILE_O_WRITE)) return false; f.write((const uint8_t*)n.c_str(), n.length()); f.close(); return true; }
uint32_t blikniDo = 0;

String cfgText(){ return "C prah_g=" + String(cfg.prahG,2) + " prah_mic=" + String(cfg.prahMic) + " rezim=" + String(cfg.rezim) + " nepotvrzeno=" + String(nepotvrzeno)
                         + " soubeh=" + String(cfg.soubeh) + " blokace=" + String(cfg.blokace); }
String cfg2Text(){ return "X zaznam=" + String(cfg2.zaznam) + " program=" + String(cfg2.program) + " prah_rana_g=" + String(cfg2.prahRanaG,1)
                         + " prah_rana_mic=" + String(cfg2.prahRanaMic) + " predvolba=" + String(cfg2.predvolba==255 ? -1 : (int)cfg2.predvolba); }

// ---------- v37: ROBUSTNOST ----------
// Serial (USB CDC) v jádře čeká bez limitu, dokud počítač data nepřečte (otevřený port, který nikdo nečte = zaseknutí).
// SER píše jen tolik, kolik se vejde; po limitu zbytek zahodí. Výpisy: 30 ms, odpovědi na příkazy a stahování: 1,5 s.
uint32_t serZahozeno = 0; void hlidej();
class SafeSer : public Print { public: uint16_t cekej = 30;
  size_t write(uint8_t c) override { return write(&c, 1); }
  // v49: (1) bez napětí na USB nikdo neposlouchá → hned zahodit. Po vytažení kabelu se knihovna USB někdy „nedozví“, že je
  //      odpojeno (Serial dál hlásí připojeno), a každý řádek pak čekal až 1,5 s (posílání záznamu: stovky řádků = minuty) –
  //      deska nereagovala na vypínač ani tlačítko a hlídač to nepoznal, protože se při čekání krmil.
  //      (2) pojistka: když se něco zahodilo, další 2 s se už nečeká vůbec (hostitel nečte – třeba uspaný počítač).
  uint32_t zahozenoMs = 0;
  size_t write(const uint8_t* b, size_t n) override { if (!usbNapajeni() || !Serial) return n;
    if (zahozenoMs && millis() - zahozenoMs < 2000 && Serial.availableForWrite() < (int)n) { serZahozeno++; return n; }
    uint32_t t0 = millis(); size_t o = 0;
    while (o < n) { int a = Serial.availableForWrite();
      if (a > 0) { size_t k = min((size_t)a, n - o); size_t w = Serial.write(b + o, k); o += w; if (!w) { if (millis() - t0 >= cekej || !usbNapajeni()) { serZahozeno++; zahozenoMs = millis(); return n; } yield(); } }
      else { if (millis() - t0 >= cekej || !Serial || !usbNapajeni()) { serZahozeno++; zahozenoMs = millis() | 1; return n; } hlidej(); yield(); } }
    zahozenoMs = 0; return n; } } SER;
// watchdog: když se cokoli zasekne (I2C akcelerometru, paměť QSPI, Bluetooth), deska se za 10 s sama restartuje.
// Spouští se jen při startu na baterku (s kabelem USB se nahrává firmware a tam by mohl překážet).
bool wdtZap = false; char resetDuvod[12] = "?";   // v46: bylo [8] – „probuzeni“/„zamrznuti“ (9 znaků) přetékaly do další proměnné
uint32_t budilP0 = 0, budilP1 = 0;   // v46: které piny desku probudily (GPIO LATCH)
uint32_t hwZiveDo = 0; void bleRadek(const String& s, uint16_t maxPokusu);
// v42: živá hlášení (tlačítko, vypínač…) do USB vždy (neblokuje), do Bluetooth jen když je otevřený panel – jinak by
//      dlouhý řádek přes Bluetooth zdržel smyčku a krátký stisk tlačítka by se ztratil
void hwHlas(const String& t){ SER.println(t); if ((int32_t)(hwZiveDo - millis()) > 0) bleRadek(t, 10); }
void hlidej(){ if (wdtZap) NRF_WDT->RR[0] = WDT_RR_RR_Reload; }
void wdtStart(){   // v45: hlídač zase zapnutý (v43–44 vypnutý kvůli hledání závady – byla to vadná deska, ne program)
  if (usbNapajeniRaw()) return;
  NRF_WDT->CONFIG = (WDT_CONFIG_HALT_Pause << WDT_CONFIG_HALT_Pos) | (WDT_CONFIG_SLEEP_Run << WDT_CONFIG_SLEEP_Pos);
  NRF_WDT->CRV = 10UL * 32768UL; NRF_WDT->RREN = WDT_RREN_RR0_Msk; NRF_WDT->TASKS_START = 1; wdtZap = true; }
bool usbNapajeniRaw(){ return (NRF_POWER->USBREGSTATUS & 1) != 0; }
void resetZjisti(){ uint32_t r = NRF_POWER->RESETREAS; NRF_POWER->RESETREAS = r;
  budilP0 = NRF_P0->LATCH; budilP1 = NRF_P1->LATCH; NRF_P0->LATCH = budilP0; NRF_P1->LATCH = budilP1;
  strcpy(resetDuvod, r & POWER_RESETREAS_DOG_Msk ? "hlidac" : r & POWER_RESETREAS_RESETPIN_Msk ? "reset" : r & POWER_RESETREAS_SREQ_Msk ? "sw" : r & POWER_RESETREAS_VBUS_Msk ? "usb" : r & POWER_RESETREAS_OFF_Msk ? "probuzeni" : r & POWER_RESETREAS_LOCKUP_Msk ? "zamrznuti" : "zapnuti"); }
// pojistka proti zacyklení při startu: 3 restarty hlídačem po sobě → nouzový start bez samokontroly zapojení
bool nouzovy = false;
void startPocitadlo(){ uint8_t n = NRF_POWER->GPREGRET2 & 0x0F; if (strcmp(resetDuvod, "hlidac") == 0) n++; else n = 0;
  if (n >= 3) { nouzovy = true; n = 0; } NRF_POWER->GPREGRET2 = (NRF_POWER->GPREGRET2 & 0xF0) | n; }

// ---------- výstup: odpověď jde tam, odkud přišel příkaz (USB nebo Bluetooth) ----------
BLEUart bleuart;
bool hidZap = true;   // v25: v režimu střelnice false – spoušť není klávesnice
bool odemcenoBle = false, odemcenoUsb = false;   // v25: zámek
uint8_t zdrojPrikazu = 0;            // 0 = USB, 1 = Bluetooth
// spojení s telefonem = to, které si zapnulo odběr UART (Quest ho nemá)
int uartSpojeni(){ for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (Bluefruit.connected(h) && bleuart.notifyEnabled(h)) return h; return -1; }
bool bleOK(){ return uartSpojeni() >= 0; }
// řádek po kouscích podle MTU spojení (knihovna delší zprávu jen ořízne)
bool bleZasek = false;   // poslední posílání do telefonu se nepovedlo (spojení vázne)
uint32_t bleZasekMs = 0;  // v50: kdy naposledy vázlo – další 2 s se do telefonu nic nečeká (jinak víc řádků za sebou = každý až 2 s)
void bleRadek(const String& s, uint16_t maxPokusu = 400){ int h = uartSpojeni(); if (h < 0) return;
  if (bleZasekMs && millis() - bleZasekMs < 2000) { bleZasek = true; return; }   // v50: spojení právě vázlo – nečekat znovu
  BLEConnection* c = Bluefruit.Connection((uint16_t)h); uint16_t kus = 20;
  if (c) { uint16_t m = c->getMtu(); if (m > 23) kus = m - 3; }
  String t = s + "\n"; const uint8_t* d = (const uint8_t*)t.c_str(); uint32_t n = t.length();
  // notifikace se může nevejít do fronty (iPhone posílá jednu za ~30 ms) – pak počkat a poslat znovu, nic neztratit
  for (uint32_t o = 0; o < n; o += kus) { uint32_t k = min((uint32_t)kus, n - o);
    bool ok = false;
    for (int pokus = 0; pokus < maxPokusu; pokus++) { hlidej(); if (!Bluefruit.connected((uint16_t)h) || !bleuart.notifyEnabled((uint16_t)h)) { bleZasek = true; return; }
      if (bleuart.write((uint16_t)h, d + o, k) == k) { ok = true; break; } delay(5); }
    if (!ok) { bleZasek = true; bleZasekMs = millis() | 1; return; } }
  bleZasekMs = 0;   // 2 s se nic neodeslalo → vzdát; aplikace se sama znovu připojí a záznam si vyžádá znovu
}
void out(const String& s){
  if (zdrojPrikazu == 1) bleRadek(s);
  else { SER.cekej = 1500; SER.println(s); SER.cekej = 30; }
}
void outObe(const String& s){ SER.println(s); bleRadek(s, 30); }   // v37: hlášení nesmí blokovat (max ~150 ms na kus)

// ---------- akcelerometr + gyroskop LSM6DS3TR-C přímo přes I2C ----------
int imuStav = -99;            // 0 = OK
TwoWire* imuBus = nullptr; uint8_t imuAddr = 0;
int who[4] = {-2,-2,-2,-2};   // WHO_AM_I: Wire1 0x6A, Wire1 0x6B, Wire 0x6A, Wire 0x6B
const char* imuKde = "-";
int imuRead(TwoWire* b, uint8_t a, uint8_t reg){ b->beginTransmission(a); b->write(reg); if(b->endTransmission(false)!=0) return -1;
  if(b->requestFrom(a,(uint8_t)1)!=1) return -1; return b->read(); }
void imuWrite(uint8_t reg, uint8_t val){ imuBus->beginTransmission(imuAddr); imuBus->write(reg); imuBus->write(val); imuBus->endTransmission(); }
bool imuAccel(float &x,float &y,float &z){
  imuBus->beginTransmission(imuAddr); imuBus->write(0x28); if(imuBus->endTransmission(false)!=0) return false;
  if(imuBus->requestFrom(imuAddr,(uint8_t)6)!=6) return false;
  int16_t r[3]; for(int i=0;i<3;i++){ uint8_t l=imuBus->read(), h=imuBus->read(); r[i]=(int16_t)((h<<8)|l); }
  x=r[0]*0.000488f; y=r[1]*0.000488f; z=r[2]*0.000488f; return true; }
bool imuGyro(int16_t g[3]){   // surová data, 70 mdps na jednotku (rozsah ±2000 °/s)
  imuBus->beginTransmission(imuAddr); imuBus->write(0x22); if(imuBus->endTransmission(false)!=0) return false;
  if(imuBus->requestFrom(imuAddr,(uint8_t)6)!=6) return false;
  for(int i=0;i<3;i++){ uint8_t l=imuBus->read(), h=imuBus->read(); g[i]=(int16_t)((h<<8)|l); } return true; }
void imuInit(){
  TwoWire* busy[2] = { nullptr, &Wire };
  const char* jm[2] = { "Wire1", "Wire" };
#if WIRE_INTERFACES_COUNT > 1
  busy[0] = &Wire1;
#endif
  const uint8_t adr[2] = {0x6A, 0x6B};
  // v38: vnější sběrnice Wire leží na D4/D5 = vypínač a jeho zem v zapojení 2 → nikdy ji nezkoušet (sepnutý vypínač by zkratoval SDA se SCL a sběrnice by se zasekla)
  for(int b=0;b<1;b++){ if(!busy[b]) continue; busy[b]->begin(); busy[b]->setClock(400000);
    for(int a=0;a<2;a++){ int w=imuRead(busy[b],adr[a],0x0F); who[b*2+a]=w;
      if(!imuBus && (w==0x69||w==0x6A)){ imuBus=busy[b]; imuAddr=adr[a]; imuKde=jm[b]; } } }
  if(!imuBus){ imuStav=-1; return; }
  imuWrite(0x12,0x01); delay(20);   // reset
  imuWrite(0x12,0x44);              // BDU + auto-increment
  imuWrite(0x10,0x84);              // 1,66 kHz, ±16 g
  imuStav=0; }
extern uint8_t hodnZap;
void gyroNastav(){ if (imuStav == 0) imuWrite(0x11, cfg2.zaznam ? 0x8C : hodnZap ? 0x5C : 0x00); }   // gyro 1,66 kHz ±2000 °/s (záznam), 208 Hz (jen hodnocení ran), nebo vypnuto
BLEDis bledis;
BLEHidAdafruit blehid;
BLEBas blebas;

// ---------- mikrofon ----------
short micBuf[256];
volatile int      micSpicka   = 0;    // špička v posledním bloku
volatile uint32_t micCasPrahu = 0;    // kdy naposledy přešel práh
volatile int      micMax05    = 0;
volatile int      micMaxZ     = 0;    // pro záznam: maximum od posledního vzorku

void onPDMdata() {
  int n = PDM.available();
  PDM.read(micBuf, n);
  int pk = 0;
  for (int i = 0; i < n / 2; i++) { int v = abs(micBuf[i]); if (v > pk) pk = v; }
  micSpicka = pk;
  if (pk > micMax05) micMax05 = pk;
  if (pk > micMaxZ) micMaxZ = pk;
  if (pk > cfg.prahMic) micCasPrahu = millis();
}

uint32_t accCasPrahu = 0, posledniVystrel = 0, posledniVypis = 0, pustitV = 0, cekaPotvrzeni = 0; uint8_t prvniSignal = 0;
float accMax05 = 0;

void startAdv() {
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  if (hidZap) { Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD); Bluefruit.Advertising.addService(blehid); }
  else Bluefruit.Advertising.addService(bleuart);   // střelnice: jen služba pro aplikaci
  Bluefruit.Advertising.addName();        // v inzerci se jméno případně zkrátí…
  Bluefruit.ScanResponse.addName();       // …celé jméno je v odpovědi na skenování
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0);
}
// po připojení prvního zařízení (Quest nebo telefon) se dál inzeruje, aby se mohlo připojit i druhé
// výpis do Serial Monitoru: kdo se připojil, proč se odpojil, jak dopadlo párování (proměnné jsou výš u parovaniHotovo)
void priPripojeni(uint16_t h){ logPripojeni = h; BLEConnection* cc = Bluefruit.Connection(h); if (cc) cc->requestConnectionParameter(6); if (Bluefruit.connected() < 3) Bluefruit.Advertising.start(0); }
void priOdpojeni(uint16_t h, uint8_t duvod){ logOdpojeni = h; logDuvod = duvod; odemcenoBle = false; }   // v25: po odpojení zase zamčeno
uint32_t bleZvukMs = 0;   // v47: zvuk připojení/odpojení nejvýš jednou za 20 s (dva telefony se střídaly → pípání dokola a vybíjení)
bool bleZvukSmi(){ uint32_t n = millis(); if (bleZvukMs && n - bleZvukMs < 6000) return false; bleZvukMs = n; return true; }
extern uint8_t rezim;
uint8_t bleDenik = 0;   // v54: BLE události do deníku, nejvýš 10 za start (aby přepojování dokola neopotřebovalo paměť)
void bleDo(const String& t){ if (bleDenik < 10) { bleDenik++; denik(t + " rezim=" + (rezim == 0 ? "DOMA" : "STRELNICE")); } }
// v54: hlásit jen ustálený stav (2,5 s beze změny) – při rychlém přepojení nic, jinak „připojeno“ / „odpojeno“ podle skutečnosti
int8_t bleHlaseno = -1; bool bleStavPosl = false; uint32_t bleStavOd = 0;
void bleHlasKrok(){ bool st = Bluefruit.connected() > 0; uint32_t n = millis();
  if (st != bleStavPosl) { bleStavPosl = st; bleStavOd = n; return; }
  if (bleHlaseno < 0) { if (n > 4000) bleHlaseno = st; return; }   // po startu stav jen převzít
  if ((int8_t)st != bleHlaseno && n - bleStavOd > 2500) { bleHlaseno = st; if (bleZvukSmi()) zvuk(st ? H_PRIPOJENO : H_ODPOJENO); } }
void bleLogy(){ bleHlasKrok();
  if (logPripojeni >= 0) { char jm[24] = {0}; BLEConnection* c = Bluefruit.Connection(logPripojeni); (void)c;   // jméno protistrany NEČÍST – je to dotaz do telefonu uprostřed jeho připojování a telefon pak spojení ukončí
    SER.print("BLE pripojeno h="); SER.print(logPripojeni); SER.print(" "); SER.println(jm[0] ? jm : "?"); bleDo(String("BLE pripojeno h=") + logPripojeni); logPripojeni = -1; }
  if (logOdpojeni >= 0) { SER.print("BLE odpojeno h="); SER.print(logOdpojeni); char hx[6]; snprintf(hx, sizeof hx, "%02X", logDuvod); SER.print(" duvod 0x"); SER.print(hx);
    SER.println(logDuvod == 0x13 ? " (telefon ukoncil)" : logDuvod == 0x08 ? " (vyprsel cas)" : logDuvod == 0x3D ? " (chyba sifrovani)" : logDuvod == 0x05 ? " (chyba overeni / parovani)" : logDuvod == 0x16 ? " (spoust ukoncila)" : logDuvod == 0x3E ? " (spojeni se nenavazalo)" : "");
    { char hy[6]; snprintf(hy, sizeof hy, "%02X", logDuvod); bleDo(String("BLE odpojeno h=") + logOdpojeni + " duvod 0x" + hy + (logDuvod == 0x13 ? " (protistrana ukoncila)" : logDuvod == 0x08 ? " (vyprsel cas – daleko/ruseni)" : logDuvod == 0x3D || logDuvod == 0x05 ? " (parovani/sifrovani – smaz pary)" : "")); }
    logOdpojeni = -1; }
  if (logParovani >= 0) { SER.print("BLE parovani h="); SER.print(logParovani); char ha[6]; snprintf(ha, sizeof ha, "%02X", logAuth); SER.print(" vysledek 0x"); SER.println(ha); bleDo(String("BLE parovani vysledek 0x") + ha + (logAuth == 0 ? " (OK)" : " (SELHALO)")); logParovani = -1; } }

// klávesa jen do spojení, které má zapnuté HID (Quest); telefon s aplikací ji nedostane
// HID klávesy jen do Questu: spojení, které odebírá UART, je telefon s aplikací → tomu nic neposílat
bool jeQuest(uint16_t h){ return hidZap && Bluefruit.connected(h) && !bleuart.notifyEnabled(h); }
void hidReport(uint8_t key){
  uint8_t kc[6] = {key,0,0,0,0,0};
  for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (jeQuest(h)) blehid.keyboardReport(h, 0, kc);
}
void hidRelease(){ for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (jeQuest(h)) blehid.keyRelease(h); }

void pustitKlavesu(){ for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (jeQuest(h)) {
      if (klTyp == 1) blehid.mouseButtonRelease(h); else if (klTyp == 2) blehid.consumerKeyRelease(h); else blehid.keyRelease(h); } }
void vystrel(const char* zdroj) {
  posledniVystrel = millis();
  hodnotRanu(posledniVystrel);
  uint8_t doQuestu = 0, spojeni = Bluefruit.connected();
  for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (jeQuest(h)) doQuestu++;
  if (Bluefruit.connected()) {
    for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (jeQuest(h)) {
      if (klTyp == 1) blehid.mouseButtonPress(h, (uint8_t)klKod);
      else if (klTyp == 2) blehid.consumerKeyPress(h, klKod);
      else { uint8_t kc[6] = {(uint8_t)klKod,0,0,0,0,0}; blehid.keyboardReport(h, 0, kc); } }
    pustitV = millis() + 12; if (!pustitV) pustitV = 1; }   // pustí se ve smyčce – smyčka mezitím dál hlídá senzory
  digitalWrite(LED_GREEN, LOW);
  SER.print("E VYSTREL "); SER.print(zdroj);
  const char* kam = doQuestu ? " -> Quest" : !hidZap ? " -> nikam (rezim STRELNICE, drz tlacitko 5 s = DOMA)" : !spojeni ? " -> nikam (nic pripojeno)" : " -> nikam (pripojena jen aplikace, ne Quest)";
  SER.println(kam);
  { static uint32_t posl = 0; if (!doQuestu && (posl == 0 || millis() - posl > 60000)) { posl = millis(); bleDo(String("VYSTREL") + kam); } }
  if (cfg2.zaznam == 2 && cfg2.bezi && imuStav == 0) rana(posledniVystrel);   // režim "obojí": záznam i z VR spouště (cvaknutí naprázdno)
}

// ---------- baterka ----------
// XIAO nRF52840: dělič 1M/510k na P0.31, zapíná se VBAT_ENABLE (P0.14) = LOW. P0.14 nikdy nedávat HIGH!
float batV = 0; int batPct = -1; uint32_t posledniBat = 0;
void batInit(){
#ifdef VBAT_ENABLE
  pinMode(VBAT_ENABLE, OUTPUT); digitalWrite(VBAT_ENABLE, LOW);
#endif
  analogReadResolution(12);
}
int batProcenta(float v){   // Li-Po v klidu, zjednodušená křivka
  const float U[] = {3.30,3.50,3.60,3.70,3.75,3.80,3.85,3.92,4.00,4.10,4.20};
  if (v <= U[0]) return 0; if (v >= U[10]) return 100;
  for (int i=1;i<11;i++) if (v < U[i]) return (int)((i-1)*10 + 10*(v-U[i-1])/(U[i]-U[i-1]));
  return 100; }
String stavDeniku(){   // v46: krátký stav pro deník – napětí měří znovu (bez Bluetooth, jde i před jeho startem)
  batInit(); uint32_t sum = 0; for (int i = 0; i < 8; i++) sum += analogRead(PIN_VBAT);
  float v = sum / 8.0f / 4095.0f * 3.6f * (1510.0f / 510.0f);
  return String(" t=") + (millis() / 1000) + "s usb=" + (usbNapajeni() ? 1 : 0) + " bat=" + String(v, 2) + " zap=" + zapojeni
       + " vyp=" + vypStav() + "/" + vypTyp + " tl=" + (digitalRead(TLAC) == LOW ? 1 : 0); }
// stav nabíjení: XIAO má výstup CHG nabíječky BQ25101 na P0.17 (LOW = nabíjí se)
int nabijiSe(){ NRF_P0->PIN_CNF[17] = 0x0C; delayMicroseconds(20); return (NRF_P0->IN & (1UL << 17)) ? 0 : 1; }   // vstup s pull-up
String batText(){ String t = "B " + String(batV, 2) + " " + String(batPct) + " usb=" + String(usbNapajeni() ? 1 : 0) + " nabiji=" + String(nabijiSe());
  if (usbNapajeni() && !nabijiSe() && batV > 4.1f) t += " (plna, nebo baterka neni pripojena - zmerte napeti primo na clanku)";
  return t; }
void batMer(){
#ifdef PIN_VBAT
  uint32_t sum=0; for(int i=0;i<16;i++) sum+=analogRead(PIN_VBAT);
  float vadc = sum/16.0f/4095.0f*3.6f;          // výchozí reference 0,6 V × 6 = 3,6 V
  batV = vadc * (1510.0f/510.0f);
  batPct = batV < 2.5f ? -1 : batProcenta(batV);  // < 2,5 V = baterka nepřipojená
  blebas.write(usbNapajeni() ? 100 : (batPct >= 0 ? batPct : 100));   // v18: na USB hlásí 100 %, aby brýle neukazovaly „slabá baterie“
#endif
}

// =====================================================================
// ---------- ZÁZNAM ZE STŘELNICE (krok 8) ----------
// =====================================================================
Rec rec;
Vz ring[PRE]; uint16_t ringPos = 0, ringN = 0;
bool nahrava = false; uint32_t recT0 = 0, posledniRanaT = 0, ranaAccT = 0, ranaMicT = 0, dalsiVz = 0, posledniVzT = 0, zelenaDo = 0;
uint16_t nZaz = 0, slotu = 0, krok = 0; uint8_t polozka = 0; uint32_t unixZaklad = 0;
const char* pametTyp = "ZADNA";

#if POUZIT_QSPI
Adafruit_FlashTransport_QSPI flashTransport;
// vlastní jednoduchý ovladač čipu P25Q16H (knihovna ho v některých verzích nezná)
void fWait(){ uint8_t st = 1; uint32_t t0 = millis(); do { hlidej(); flashTransport.readCommand(0x05, &st, 1); } while ((st & 1) && millis() - t0 < 3000); }
bool fRead(uint32_t a, uint8_t* b, uint32_t n){ return flashTransport.readMemory(a, b, n); }
bool fErase4k(uint32_t a){ fWait(); flashTransport.runCommand(0x06); bool ok = flashTransport.eraseCommand(0x20, a); fWait(); return ok; }
bool fWrite(uint32_t a, const uint8_t* b, uint32_t n){
  while (n) { uint32_t k = min(n, (uint32_t)(256 - (a & 255))); fWait(); flashTransport.runCommand(0x06);
    if (!flashTransport.writeMemory(a, b, k)) return false; fWait(); a += k; b += k; n -= k; }
  return true; }
#endif
bool flashOK = false;
const int RAM_SLOTU = 3;
static uint8_t ramSlot[RAM_SLOTU][SLOT];

bool slotCti(uint16_t i, uint32_t off, void* buf, uint32_t n){
#if POUZIT_QSPI
  if (flashOK) return fRead(i*SLOT + off, (uint8_t*)buf, n);
#endif
  if (i >= RAM_SLOTU) return false; memcpy(buf, ramSlot[i] + off, n); return true; }
void slotSmaz(uint16_t i){
#if POUZIT_QSPI
  if (flashOK) { fErase4k(i*SLOT); fErase4k(i*SLOT + 4096); return; }
#endif
  if (i < RAM_SLOTU) memset(ramSlot[i], 0xFF, SLOT); }
bool slotZapis(uint16_t i, const uint8_t* buf, uint32_t n){
  slotSmaz(i);
#if POUZIT_QSPI
  if (flashOK) return fWrite(i*SLOT, buf, n);
#endif
  if (i >= RAM_SLOTU) return false; memcpy(ramSlot[i], buf, n); return true; }
bool hlavicka(uint16_t i, Hlav& h){ return i < slotu && slotCti(i, 0, &h, sizeof h) && h.magic == ZMAGIC && h.idx == i; }

uint32_t flashJedec = 0; uint8_t flashSR2 = 0; int flashTest = -1;
void pametInit(){
#if POUZIT_QSPI
  // čip na XIAO bývá po startu uspaný (deep power-down) → nejdřív probudit, jinak se neozve
  // v28: až 5 pokusů – probudit (0xAB), softwarový reset čipu (0x66 + 0x99), znovu probudit, přečíst JEDEC
  for (int pokus = 0; pokus < 5; pokus++) {
    if (pokus) { flashTransport.end(); delay(20 * pokus); }
    flashTransport.begin();
    flashTransport.runCommand(0xAB); delay(1);
    flashTransport.runCommand(0x66); delayMicroseconds(10); flashTransport.runCommand(0x99); delay(1);
    flashTransport.runCommand(0xAB); delay(1);
    uint8_t id[4] = {0,0,0,0}; flashTransport.readCommand(0x9F, id, 4); flashJedec = (uint32_t)id[0] << 16 | id[1] << 8 | id[2];
    if (flashJedec != 0 && flashJedec != 0xFFFFFF) break; }
  uint8_t vel = flashJedec & 0xFF;
  if (flashJedec != 0 && flashJedec != 0xFFFFFF && vel >= 0x10 && vel <= 0x18) {
    // čtení/zápis jde po 4 linkách → musí být zapnutý bit QE (stavový registr 2, bit 1)
    flashTransport.readCommand(0x35, &flashSR2, 1);
    if (!(flashSR2 & 0x02)) { uint8_t sr1 = 0; flashTransport.readCommand(0x05, &sr1, 1); uint8_t w[2] = { sr1, (uint8_t)(flashSR2 | 0x02) };
      flashTransport.runCommand(0x06); flashTransport.writeCommand(0x01, w, 2); fWait();
      flashTransport.readCommand(0x35, &flashSR2, 1);
      if (!(flashSR2 & 0x02)) { uint8_t w2 = flashSR2 | 0x02; flashTransport.runCommand(0x06); flashTransport.writeCommand(0x31, &w2, 1); fWait(); flashTransport.readCommand(0x35, &flashSR2, 1); } }
    uint32_t velikost = 1UL << vel;
    // zkouška: poslední sektor smazat, zapsat vzor, přečíst zpět
    uint32_t ta = velikost - 4096; uint8_t vzor[16], zpet[16]; for (int i = 0; i < 16; i++) vzor[i] = 0xA5 ^ (i * 37);
    flashOK = true; fErase4k(ta); fWrite(ta, vzor, 16); memset(zpet, 0, 16); fRead(ta, zpet, 16);
    flashTest = memcmp(vzor, zpet, 16) == 0 ? 1 : 0; fErase4k(ta);
    flashOK = flashTest == 1;
    if (flashOK) { slotu = min((uint32_t)255, velikost / SLOT - 1); pametTyp = "QSPI"; }   // poslední slot je zkušební
  }
#endif
  if (!flashOK) { slotu = RAM_SLOTU; pametTyp = "RAM"; memset(ramSlot, 0xFF, sizeof ramSlot); }
  Hlav h; nZaz = 0;
  while (nZaz < slotu && hlavicka(nZaz, h)) { krok = h.krok + 1; polozka = h.polozka; nZaz++; }
}

void zacniZaznam(uint32_t T){
  memset(&rec.h, 0, sizeof rec.h);
  uint16_t n = ringN, start = (ringPos + PRE - ringN) % PRE;
  for (uint16_t k = 0; k < n; k++) rec.v[k] = ring[(start + k) % PRE];
  rec.h.nVz = n;
  recT0 = posledniVzT - (uint32_t)(n ? n - 1 : 0) * PERIODA;
  ringN = 0; ringPos = 0; nahrava = true;
}
void rana(uint32_t T){
  if (nahrava && T - posledniRanaT < minMezeraRan()) return;   // stejná rána podruhé (VR spoušť + ostrá detekce)
  if (!nahrava) zacniZaznam(T);
  // v32: až 20 ran v záznamu – 4 v ranaMs, dalších 16 v rezervě hlavičky (pistolové drily, dávky z PDW)
  uint16_t ms = (uint16_t)min((uint32_t)65535, T - recT0);
  if (rec.h.nRan < 4) { rec.h.ranaMs[rec.h.nRan] = ms; rec.h.nRan++; }
  else if (rec.h.nRan < MAX_RAN) { memcpy(&rec.h.rez[(rec.h.nRan - 4) * 2], &ms, 2); rec.h.nRan++; }
  posledniRanaT = T; zelenaDo = T + 200; digitalWrite(LED_GREEN, LOW);
  hodnotRanu(T);
}
void ukonciZaznam(){
  nahrava = false;
  if (nZaz >= slotu && !flashOK && slotu > 1) {   // náhradní RAM: nejstarší záznam zahodit, ostatní posunout
    memmove(ramSlot[0], ramSlot[1], (size_t)(slotu - 1) * SLOT); memset(ramSlot[slotu - 1], 0xFF, SLOT);
    for (uint16_t i = 0; i < slotu - 1; i++) { Hlav* hh = (Hlav*)ramSlot[i]; if (hh->magic == ZMAGIC) hh->idx = i; }
    nZaz = slotu - 1;
  }
  if (nZaz >= slotu) { outObe("E PAMET_PLNA"); zvuk(H_PAMET_PLNA); return; }
  Hlav& h = rec.h;
  h.magic = ZMAGIC; h.idx = nZaz; h.krok = krok; h.program = cfg2.program; h.perioda = PERIODA;
  h.unix0 = unixZaklad ? unixZaklad + recT0 / 1000 : 0; h.up0 = recT0; h.bat = (int8_t)batPct;
  h.predvolba = cfg2.predvolba; h.polozka = polozka;
  uint32_t len = sizeof(Hlav) + (uint32_t)h.nVz * sizeof(Vz);
  bool ok = slotZapis(nZaz, (uint8_t*)&rec, len);
  if (nZaz + 1 < slotu) { Hlav x; if (hlavicka(nZaz + 1, x)) slotSmaz(nZaz + 1); }   // starý záznam za koncem pryč
  if (ok) { outObe("N " + String(nZaz) + " krok=" + String(krok) + " ran=" + String(h.nRan)); nZaz++; krok++; }
  else outObe("E ZAPIS");
}
void zaznamVzorek(float ax, float ay, float az){
  Vz v; int16_t g[3] = {0,0,0}; imuGyro(g); memcpy(v.g, g, 6);
  float a[3] = {ax, ay, az};
  for (int i = 0; i < 3; i++) { int q = (int)lroundf(a[i] * 8.0f); v.a[i] = (int8_t)constrain(q, -127, 127); }
  int m = micMaxZ; micMaxZ = 0; v.mic = (uint8_t)min(255, m >> 7);
  if (!nahrava) { ring[ringPos] = v; ringPos = (ringPos + 1) % PRE; if (ringN < PRE) ringN++; }
  else if (rec.h.nVz < MAXV) rec.v[rec.h.nVz++] = v;
}

// base64 pro přenos záznamu textem
const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
String b64(const uint8_t* d, int n){ String s; s.reserve((n+2)/3*4);
  for (int i = 0; i < n; i += 3) { uint32_t x = (uint32_t)d[i] << 16 | (i+1<n ? d[i+1] << 8 : 0) | (i+2<n ? d[i+2] : 0);
    s += B64[(x>>18)&63]; s += B64[(x>>12)&63]; s += i+1<n ? B64[(x>>6)&63] : '='; s += i+2<n ? B64[x&63] : '='; } return s; }
void posliZaznam(int i){
  Hlav h; if (i < 0 || !hlavicka(i, h)) { out("R chyba " + String(i)); return; }
  uint32_t len = sizeof(Hlav) + (uint32_t)h.nVz * sizeof(Vz), sum = 0; uint8_t buf[180];
  bleZasek = false; out("R " + String(i) + " " + String(len));
  for (uint32_t off = 0; off < len; off += sizeof buf) { hlidej();
    if (bleZasek) { SER.println("! prenos zaznamu prerusen"); return; }
    if (zdrojPrikazu == 0 && !usbNapajeni()) { denik("prenos zaznamu prerusen – vytazeno USB" + stavDeniku()); return; }   // v49   // spojení vázne – nepokračovat, ať se spoušť nezasekne
    uint32_t n = min((uint32_t)sizeof buf, len - off); slotCti(i, off, buf, n);
    for (uint32_t k = 0; k < n; k++) sum += buf[k];
    out("r " + b64(buf, n));
  }
  out("R konec " + String(i) + " " + String(sum));
}
// ---------- poklepání na krabičku: 3× rychle = START, 2× = STOP (když záznam běží) ----------
// ťuk = krátká špička rázu mezi poklep_g a poklep_max; ťuky max. 0,5 s od sebe; po 0,55 s ticha se vyhodnotí.
// Ťuky těsně po ráně (otevření zbraně, vyhazovač) a cokoli silného jako rána se nepočítá.
uint8_t poklepZap = 1; float poklepG = 1.2f, poklepMax = 5.0f; const char* POKLEP_SOUBOR = "/poklep.txt";
uint8_t pkN = 0; uint32_t pkPosl = 0, pkPrvni = 0, cervenaDo = 0, barvaDo = 0; bool barvaSviti = false; float pkMax = 0; bool pkVadny = false;
// PIEP: piezo mezi D1 a GND (zapojení 1) nebo D1 a D0 (zapojení 2) – viz zapojeniNastav()
void poklepNacti(){ LfsFile f(InternalFS); char b[24] = {0};
  if (f.open(POKLEP_SOUBOR, FILE_O_READ)) { f.read(b, 23); f.close(); int z = 1; float g = 1.2f, m = 5.0f;
    if (sscanf(b, "%d %f %f", &z, &g, &m) >= 2) { poklepZap = z ? 1 : 0; poklepG = constrain(g, 0.3f, 8.0f); poklepMax = constrain(m, poklepG + 0.5f, 16.0f); } } }
bool poklepUloz(){ InternalFS.remove(POKLEP_SOUBOR); LfsFile f(InternalFS); if (!f.open(POKLEP_SOUBOR, FILE_O_WRITE)) return false;
  String t = String(poklepZap) + " " + String(poklepG, 2) + " " + String(poklepMax, 2); f.write((const uint8_t*)t.c_str(), t.length()); f.close(); return true; }
String poklepText(){ return "T poklep=" + String(poklepZap) + " poklep_g=" + String(poklepG, 1) + " poklep_max=" + String(poklepMax, 1); }
// PT-2040PQ hraje nejhlasitěji kolem 4 kHz (rezonance) – START 3 krátká vysoká, STOP 2 dlouhá nižší
uint32_t tichoDo = 0;   // do té doby se signály z mikrofonu/akcelerometru neberou (vlastní pípnutí, stisk tlačítka)
void pipni(int n, int hz, int ms){ for (int i = 0; i < n; i++) { tone(PIEP, hz, ms); delay(ms + 60); } noTone(PIEP); tichoDo = millis() + 300; }
// =====================================================================
// ---------- HLAS z pieza (verze 21) ----------
// Řeč 8 kHz / 8 bit uložená ve flash (hlasky.h, ~105 kB – RAM to nezabírá, v RAM jen 1 kB vyrovnávací paměť).
// PWM3 s nosnou 64 kHz (16 MHz / 250) a každý vzorek 8 period → 8000 vzorků/s, dvojitý buffer přes EasyDMA.
// Piezo samo nosnou 64 kHz nepřehraje (rezonance ~4 kHz) a funguje jako filtr – slyšet je jen řeč.
// pipni() používá tone() = jiný PWM blok, takže se nepřekážejí; před řečí se tone() vypne.
// =====================================================================
uint8_t hlasZap = 1, hodnZap = 0, hlasPripraven = 0; const char* HLAS_SOUBOR = "/hlas2.txt";   // v52: hlas ve výchozím stavu ZAPNUTÝ (nový soubor → i dřív vypnutý hlas se zapne)
void hlasNacti(){ LfsFile f(InternalFS); char b[4] = {0}; if (f.open(HLAS_SOUBOR, FILE_O_READ)) { int n = f.read(b, 2); f.close(); if (n >= 2) { hlasZap = b[0] == '1'; } hodnZap = 0; } }
bool hlasUloz(){ InternalFS.remove(HLAS_SOUBOR); LfsFile f(InternalFS); if (!f.open(HLAS_SOUBOR, FILE_O_WRITE)) return false; char b[2] = { char('0' + hlasZap), char('0' + hodnZap) }; f.write((const uint8_t*)b, 2); f.close(); return true; }
String hlasText(){ return "H hlas=" + String(hlasZap) + " hodnoceni=" + String(hodnZap); }

static uint16_t hBuf[2][256];
static const uint8_t* volatile hPtr = 0; volatile uint32_t hZbyva = 0; volatile bool hHraje = false; volatile uint32_t hKonec = 0;
uint8_t hFronta[8]; uint8_t hfR = 0, hfW = 0;
inline void hNaplnit(int i){ uint16_t* b = hBuf[i];
  for (int k = 0; k < 256; k++) { uint8_t s = 128; if (hZbyva) { s = *hPtr++; hZbyva--; } b[k] = (uint16_t)((s * 250u) >> 8) | 0x8000; } }
void hPinPryc(){ NRF_PWM3->ENABLE = 0; NRF_PWM3->PSEL.OUT[0] = 0xFFFFFFFFUL; pinMode(PIEP, OUTPUT); digitalWrite(PIEP, LOW); }
extern "C" void PWM3_IRQHandler(void){
  if (NRF_PWM3->EVENTS_SEQEND[0]) { NRF_PWM3->EVENTS_SEQEND[0] = 0; hNaplnit(0); }
  if (NRF_PWM3->EVENTS_SEQEND[1]) { NRF_PWM3->EVENTS_SEQEND[1] = 0; hNaplnit(1); }
  if (NRF_PWM3->EVENTS_STOPPED)   { NRF_PWM3->EVENTS_STOPPED = 0; hPinPryc(); hHraje = false; hKonec = millis(); }
}
void hSpust(uint8_t idx){
  if (idx >= HLASEK) return;
  noTone(PIEP);
  hPtr = HLASKY[idx].d; hZbyva = HLASKY[idx].n;
  hNaplnit(0); hNaplnit(1);
  NRF_PWM3->PSEL.OUT[0] = g_ADigitalPinMap[PIEP];
  NRF_PWM3->MODE = PWM_MODE_UPDOWN_Up; NRF_PWM3->PRESCALER = PWM_PRESCALER_PRESCALER_DIV_1; NRF_PWM3->COUNTERTOP = 250;
  NRF_PWM3->DECODER = (PWM_DECODER_LOAD_Common << PWM_DECODER_LOAD_Pos) | (PWM_DECODER_MODE_RefreshCount << PWM_DECODER_MODE_Pos);
  for (int s = 0; s < 2; s++) { NRF_PWM3->SEQ[s].PTR = (uint32_t)hBuf[s]; NRF_PWM3->SEQ[s].CNT = 256; NRF_PWM3->SEQ[s].REFRESH = 64000 / HL_VZORKOVANI - 1; NRF_PWM3->SEQ[s].ENDDELAY = 0; }
  NRF_PWM3->LOOP = (HLASKY[idx].n + 511) / 512 + 1;      // každá smyčka = SEQ0 + SEQ1 = 512 vzorků, +1 smyčka ticha na konec
  NRF_PWM3->SHORTS = PWM_SHORTS_LOOPSDONE_STOP_Msk;
  NRF_PWM3->EVENTS_SEQEND[0] = 0; NRF_PWM3->EVENTS_SEQEND[1] = 0; NRF_PWM3->EVENTS_STOPPED = 0; NRF_PWM3->EVENTS_LOOPSDONE = 0;
  NRF_PWM3->INTENSET = PWM_INTENSET_SEQEND0_Msk | PWM_INTENSET_SEQEND1_Msk | PWM_INTENSET_STOPPED_Msk;
  NVIC_SetPriority(PWM3_IRQn, 6); NVIC_ClearPendingIRQ(PWM3_IRQn); NVIC_EnableIRQ(PWM3_IRQn);
  hHraje = true;
  NRF_PWM3->ENABLE = 1; NRF_PWM3->TASKS_SEQSTART[0] = 1;
}
void hlas(uint8_t idx){ if (!hlasZap || !hlasPripraven || idx >= HLASEK) return; uint8_t w = (hfW + 1) & 7; if (w == hfR) return; hFronta[hfW] = idx; hfW = w; }
void hlasStop(){ hfR = hfW; if (hHraje) { NRF_PWM3->TASKS_STOP = 1; uint32_t t0 = millis(); while (hHraje && millis() - t0 < 20) {} if (hHraje) { hPinPryc(); hHraje = false; hKonec = millis(); } } }
void hlasKrok(){ if (!hHraje && hfR != hfW && millis() - hKonec > 120) { uint8_t i = hFronta[hfR]; hfR = (hfR + 1) & 7; hSpust(i); } }
bool hlasMluvi(){ return hHraje || hfR != hfW || millis() - hKonec < 150; }   // po tu dobu se nebere mikrofon (piezo je hned vedle)
void hlasDomluv(uint32_t max){ uint32_t t0 = millis(); while (millis() - t0 < max) { hlidej(); hlasKrok(); if (!hlasMluvi()) break; delay(5); } }
void hlasUspani(const char* proc){   // volá vypnoutUplne() – řekne proč a počká, než domluví
  if (!hlasPripraven) return; hlasStop();
  if (strcmp(proc, "baterka") == 0) { zvuk(H_VYBITO); hlasDomluv(2500); } }
// pípnutí a hned slovo (START / STOP / úroveň baterky …)
void ton(int hz, int ms){ tone(PIEP, hz, ms); delay(ms + 25); }
void melodie(uint8_t idx){   // verze 25: každá událost má vlastní melodii – hlas je jen navíc
  switch (idx) {
    case H_START:     ton(3000, 100); ton(3600, 100); ton(4300, 180); break;          // nahoru
    case H_KONEC:     ton(4300, 100); ton(3600, 100); ton(3000, 260); break;          // dolů
    case H_BEZI:      ton(4000, 40); break;
    case H_PRIPOJENO: ton(3300, 70); ton(4300, 90); break;
    case H_ODPOJENO:  ton(4300, 70); ton(3300, 90); break;
    case H_SLABA:     for (int i = 0; i < 3; i++) { ton(3000, 250); delay(150); } break;   // 3 dlouhé pomalé
    case H_VYBITO:    ton(3600, 250); ton(3000, 600); break;
    case H_PAMET_PLNA: case H_CHYBA_SENZORU: ton(3000, 800); break;
    case H_NABIJI:    ton(3000, 50); break;
    default: break; }
  noTone(PIEP); tichoDo = millis() + 300; }
void zvuk(uint8_t idx){ hlasStop(); melodie(idx); hlas(idx); }
void pipniARekni(int n, int hz, int ms, uint8_t idx){ hlasStop();
  if (idx == H_START || idx == H_KONEC || idx == H_BEZI) melodie(idx); else pipni(n, hz, ms);
  hlas(idx); }

// ---------- HODNOCENÍ KAŽDÉ RÁNY podle gyroskopu (stejná pravidla jako stránka zaznam.html) ----------
// rychlost švihu |ω| v °/s každých 10 ms do kruhu 1,28 s; 320 ms po ráně se vyhodnotí:
//   před  = nejvyšší rychlost 600–150 ms před ranou, těsně = průměr posledních 150 ms, po = průměr 100–300 ms po ráně
//   těsně < 0,4·před → „zastavil jsi“, těsně < 0,75·před → „zpomaluješ“, po/těsně < 0,6 → „dotáhni švih“, jinak „dobře“
//   před < 30 °/s (stojící zbraň) → mlčí
const int HR_N = 128; uint16_t hrMag[HR_N]; uint8_t hrPos = 0; uint32_t hrT = 0, hrPosledni = 0;   // hrMag v 0,1 °/s
uint32_t hodnRanaT = 0;               // rána čekající na vyhodnocení
uint8_t hodnVysl[2]; uint8_t hodnN = 0; uint32_t hodnPosledniRana = 0;
void hodnotRanu(uint32_t T){ if (!hodnZap || imuStav != 0 || cfg2.program >= 10) return;   // v32: kulové programy se hlasem nehodnotí (rozbor v aplikaci)
  if (T - hodnPosledniRana < 150 && hodnPosledniRana) return; hodnPosledniRana = T; hodnRanaT = T; hlasStop(); }
float hrPrumer(uint32_t od, uint32_t doT, bool maximum){   // čas v ms vůči hrT (poslední vzorek)
  float s = 0, m = 0; int n = 0;
  for (int k = 0; k < HR_N; k++) { uint32_t t = hrT - (uint32_t)k * 10; if ((int32_t)(t - od) < 0) break; if ((int32_t)(t - doT) > 0) continue;
    float v = hrMag[(hrPos + HR_N - 1 - k) % HR_N] * 0.1f; s += v; n++; if (v > m) m = v; }
  return maximum ? m : (n ? s / n : 0); }
void hodnoceniKrok(uint32_t now){
  if (!hodnZap || imuStav != 0) return;
  if ((int32_t)(now - hrPosledni) >= 10) { hrPosledni = now; int16_t g[3];
    if (imuGyro(g)) { float m = sqrtf((float)g[0]*g[0] + (float)g[1]*g[1] + (float)g[2]*g[2]) * 0.07f; hrMag[hrPos] = (uint16_t)min(m * 10.0f, 65535.0f); hrPos = (hrPos + 1) % HR_N; hrT = now; } }
  if (hodnRanaT && now - hodnRanaT >= 320) { uint32_t T = hodnRanaT; hodnRanaT = 0;
    float pred = hrPrumer(T - 600, T - 150, true), tesne = hrPrumer(T - 150, T, false), po = hrPrumer(T + 100, T + 300, false);
    int8_t v = -1;
    outObe("R hodnoceni pred=" + String(pred, 0) + " tesne=" + String(tesne, 0) + " po=" + String(po, 0) + " -> " + String(v < 0 ? "-" : HLASKY[v].jm));
    if (v >= 0 && hodnN < 2) hodnVysl[hodnN++] = v; }
  // mluvit až v klidu (900 ms bez rány), ať řeč neruší druhou ránu dubletu
  if (hodnN && !hodnRanaT && now - hodnPosledniRana > 900) { for (uint8_t i = 0; i < hodnN; i++) hlas(hodnVysl[i]); hodnN = 0; }
}
// varování: slabá baterka (každých 10 min), nabíjení po připojení USB
uint32_t hlasBatT = 0; bool hlasUsb = false;
void hlasHlidej(uint32_t now){
  bool usb = usbNapajeni(); if (usb && !hlasUsb && now > 3000) zvuk(H_NABIJI);
  if (usb != hlasUsb && now > 3000) denik(String(usb ? "USB pripojeno" : "USB odpojeno") + stavDeniku());   // v46
  if (!usb && hlasUsb) zdrojPrikazu = 1;   // v49: kabel pryč → odpovědi už jen do Bluetooth
  hlasUsb = usb;
  if (!usb && batPct >= 0 && batPct < 15 && (hlasBatT == 0 || now - hlasBatT > 600000UL)) { hlasBatT = now; zvuk(H_SLABA); }
}
// ---------- tlačítko na víčku (TS6601, mezi D2 a GND): krátce = START / STOP, dlouze (2 s) = baterka barvou + pípnutí ----------
uint32_t tlDole = 0; bool tlDlouhe = false, tlPred = false, tlVyp = false;
// ---------- REŽIM DOMA / STŘELNICE (verze 24) ----------
uint8_t rezim = 0; const char* REZ_SOUBOR = "/rezim.txt";   // 0 = doma, 1 = střelnice
void rezimNacti(){ LfsFile f(InternalFS); char c = 0; if (f.open(REZ_SOUBOR, FILE_O_READ)) { if (f.read((uint8_t*)&c, 1) == 1 && (c == '0' || c == '1')) rezim = c - '0'; f.close(); } }
void rezimUloz(){ InternalFS.remove(REZ_SOUBOR); LfsFile f(InternalFS); if (f.open(REZ_SOUBOR, FILE_O_WRITE)) { char c = '0' + rezim; f.write((const uint8_t*)&c, 1); f.close(); } }
String rezimText(){ return String("M rezim=") + (rezim == 0 ? "doma" : "strelnice") + (cfg2.bezi ? " zaznam bezi" : ""); }
void rezimAplikuj(){ cfg2.zaznam = rezim == 0 ? 2 : 1; cfg2Uloz(); gyroNastav(); }   // doma: VR spoušť + záznam, střelnice: jen záznam
void rezimNastav(uint8_t r){ if (cfg2.bezi) zaznamStop(); bool zmena = r != rezim; rezim = r; rezimUloz(); rezimAplikuj();
  pipniARekni(rezim == 0 ? 1 : 2, 3000, 120, rezim == 0 ? H_DOMA : H_STRELNICE); outObe(rezimText());
  if (zmena) { hlasDomluv(2000); outObe("E RESTART zmena rezimu"); delay(300); NVIC_SystemReset(); } }   // v25: jiný Bluetooth profil → restart

// ---------- TLAČÍTKO: 1× start, 2× konec, 2 s baterie, 5 s přepnout režim ----------
uint8_t tlKliky = 0; uint32_t tlPustil = 0;
void tlKlik(uint8_t n, uint32_t now){
  if (n == 1) {
    if (!cfg2.bezi) { zaznamStart(); digitalWrite(LED_GREEN, LOW); zelenaDo = now + 1500; pipniARekni(3, 4000, 70, H_START); }
    else pipniARekni(1, 4000, 40, H_BEZI);                       // omylem 1× při běžícím záznamu → nic se nezastaví
  } else {
    if (cfg2.bezi) { zaznamStop(); digitalWrite(LED_RED, LOW); cervenaDo = now + 1500; pipniARekni(2, 3200, 220, H_KONEC); }
    else pipni(2, 3000, 40);                                      // záznam neběží – 2 krátká nižší pípnutí
  }
  outObe("T tlacitko " + String(n) + "x -> " + (cfg2.bezi ? "zaznam bezi" : "zaznam stoji")); outObe(stavText()); }
void tlacitkoKrok(uint32_t now){ bool dole = digitalRead(TLAC) == LOW || (TL2 >= 0 && digitalRead(TL2) == LOW);
  // v31: ochrana proti „trvale stisknutému“ tlačítku (zkrat D2 na GND, přimáčknuté víčkem): po startu se tlačítko bere
  //      až poté, co bylo aspoň jednou puštěné, a stisk delší než 8 s se ignoruje do puštění – jinak by spoušť dokola měnila režim
  static bool tlVidelPustene = false, tlZaseknute = false;
  if (!dole) { tlVidelPustene = true; if (tlZaseknute) { tlZaseknute = false; outObe("E TLACITKO uvolneno"); } }
  if (dole && tlDole && now - tlDole > 8000 && !tlZaseknute) { tlZaseknute = true; outObe(zapojeni == 2 ? "E TLACITKO_ZASEKLE D9 je trvale spojene s D10" : "E TLACITKO_ZASEKLE D2 je trvale na GND"); }
  if (!tlVidelPustene || tlZaseknute) { tlPred = dole; if (dole && !tlDole) tlDole = now; return; }
  if (dole) tichoDo = now + 600;                                  // stisk tlačítka není výstřel
  if (dole && !tlPred) { tlDole = now; tlDlouhe = false; tlVyp = false; if (!hlasMluvi()) tone(PIEP, 4000, 25); hwHlas("E TLACITKO stisk"); }   // v41: cvaknutí pípnutím = tlačítko funguje
  if (dole && !tlDlouhe && tlDole && now - tlDole > 2000) { tlDlouhe = true; barvaDo = now + 3000; batMer();
    pipniARekni(batPct >= 50 ? 2 : 1, 3000, 60, batPct >= 50 ? H_BAT_PLNA : H_BAT_PUL); outObe(batText()); }
  if (dole && tlDlouhe && !tlVyp && tlDole && now - tlDole > 5000) { tlVyp = true; rezimNastav(rezim ? 0 : 1); }   // 5 s = přepnout režim
  if (!dole && tlPred && tlDole && !tlDlouhe && now - tlDole > 20) { tlKliky++; tlPustil = now; }   // v42: stačí 20 ms (rychlé ťuknutí)   // krátký stisk
  if (tlKliky && !dole && now - tlPustil > 400) { uint8_t n = tlKliky; tlKliky = 0; tlKlik(n, now); }   // 0,4 s bez dalšího stisku → vyhodnotit
  if (!dole) tlDole = 0; tlPred = dole; }
void zaznamStart(){ if (!cfg2.zaznam) { cfg2.zaznam = 1; gyroNastav(); }
  if (!cfg2.bezi) { polozka++; krok = 0; } cfg2.bezi = 1; ringN = 0; ringPos = 0; cfg2Uloz(); }
void zaznamStop(){ if (nahrava) ukonciZaznam(); cfg2.bezi = 0; cfg2Uloz(); }
void poklepKrok(float raz, uint32_t now){
  if (!poklepZap || imuStav != 0) return;
  bool poRane = (posledniRanaT && now - posledniRanaT < 4000) || (posledniVystrel && now - posledniVystrel < 4000 && cfg2.zaznam != 1);
  if (raz >= poklepMax || raz >= cfg2.prahRanaG || nahrava) { if (pkN) pkVadny = true; pkPosl = now; return; }
  if (raz > poklepG) {
    if (now - pkPosl >= 70 || pkN == 0) { if (pkN == 0) { pkPrvni = now; pkMax = 0; pkVadny = false; } pkN++; }   // nový ťuk (dozvuk do 70 ms je pořád tentýž)
    pkPosl = now; if (raz > pkMax) pkMax = raz; if (poRane) pkVadny = true;
    return; }
  if (pkN && now - pkPosl > 550) {   // ticho → vyhodnotit
    String co = "nic";
    if (!pkVadny && now - pkPrvni < 2500) {
      if (pkN == 3 && !cfg2.bezi) { zaznamStart(); co = "START"; digitalWrite(LED_GREEN, LOW); zelenaDo = now + 1500; }
      else if (pkN == 2 && cfg2.bezi) { zaznamStop(); co = "STOP"; digitalWrite(LED_RED, LOW); cervenaDo = now + 1500; } }
    outObe("T poklepani n=" + String(pkN) + " sila=" + String(pkMax, 1) + (pkVadny ? " (po rane / prilis silne)" : "") + " -> " + co);
    if (co == "START") { pipniARekni(3, 4000, 70, H_START); outObe(stavText()); } else if (co == "STOP") { pipniARekni(2, 3200, 220, H_KONEC); outObe(stavText()); }
    pkN = 0; pkMax = 0; pkVadny = false; }
}

String jmenoBezMezer(){ String j = jmeno; j.replace(" ", "_"); return j; }
String stavText(){
 return "S verze=54 zap=" + String(zapojeni) + " batv=" + String(batV, 2) + " reset=" + resetDuvod + " hlidac=" + String(wdtZap ? 1 : 0) + (nouzovy ? " nouzovy=1" : "") + " usb_zahozeno=" + String(serZahozeno) + " bezi=" + String(cfg2.bezi) + " zaznam=" + String(cfg2.zaznam) + " program=" + String(cfg2.program) + " polozka=" + String(polozka) + " krok=" + String(krok)
       + " pamet=" + pametTyp + " zaznamu=" + String(nZaz) + " kapacita=" + String(slotu) + " bat=" + String(batPct)
       + " nahrava=" + String(nahrava ? 1 : 0) + " cas=" + String(unixZaklad ? 1 : 0) + " imu=" + String(imuStav == 0 ? 1 : 0)
       + " predvolba=" + String(cfg2.predvolba == 255 ? -1 : (int)cfg2.predvolba) + " flash=" + String((unsigned long)flashJedec, HEX) + " sr2=" + String(flashSR2, HEX) + " test=" + String(flashTest) + " jmeno=" + jmenoBezMezer() + " klavesa=" + klNazev + " nab=" + String(nabMa) + " usin=" + String(usinMin) + " usb=" + String(usbNapajeni() ? 1 : 0) + " poklep=" + String(poklepZap) + " poklep_g=" + String(poklepG, 1) + " poklep_max=" + String(poklepMax, 1);
}
String pvText(int i){ const Predvolba& p = pv[i];
  return "P " + String(i) + "|" + String(p.nazev) + "|" + String(p.c.prahG,2) + "|" + String(p.c.prahMic) + "|" + String(p.c.rezim) + "|"
       + String(p.c.soubeh) + "|" + String(p.c.blokace) + "|" + String(p.c2.zaznam) + "|" + String(p.c2.program) + "|"
       + String(p.c2.prahRanaG,1) + "|" + String(p.c2.prahRanaMic); }

// nové příkazy kroku 8; vrací true, pokud příkaz zpracoval
bool prikaz2(const String& k, const String& v){
  if (k == "stav") { out(stavText()); out(zamekText(zdrojPrikazu)); return true; }
  if (k == "start") { zaznamStart(); out(stavText()); return true; }
  if (k == "stop")  { zaznamStop(); out(stavText()); return true; }
  if (k == "poklep" || k == "poklep_g" || k == "poklep_max") { if (v.length()) {
        if (k == "poklep") poklepZap = v.toInt() ? 1 : 0; else if (k == "poklep_g") poklepG = constrain(v.toFloat(), 0.3f, 8.0f); else poklepMax = constrain(v.toFloat(), 0.8f, 16.0f);
        if (poklepMax < poklepG + 0.5f) poklepMax = poklepG + 0.5f; if (!poklepUloz()) { out("CHYBA ulozeni"); return true; } }
      out(poklepText()); return true; }
  if (k == "baterka") { batMer(); barvaDo = millis() + 3000; out(batText()); return true; }
  if (k == "pipni") { out("OK pipam"); pipni(2, 4000, 90); return true; }
  if (k == "piny") {   // v31: diagnostika tlačítka a vypínače – čtení s pull-upem i pull-downem (volný pin = 1/0)
    String t = "P piny zapojeni=" + String(zapojeni); const int pp[3] = { TLAC, VYPINAC, SPS };
    const char* jm[3] = { zapojeni == 2 ? "D9_tlacitko" : "D2_tlacitko", zapojeni == 2 ? "D4_vypinac" : "D3_vypinac", zapojeni == 2 ? "D7_spinac_spouste" : "D0_spinac_spouste" };
    for (int i = 0; i < 3; i++) { pinMode(pp[i], INPUT_PULLUP); delayMicroseconds(300); int u = digitalRead(pp[i]); pinMode(pp[i], INPUT_PULLDOWN); delayMicroseconds(300); int d = digitalRead(pp[i]); pinMode(pp[i], INPUT_PULLUP);
      t += String(" ") + jm[i] + "=" + (u == HIGH && d == LOW ? "volny" : u == LOW ? "GND" : "3V3"); }
    t += " vypinac_typ=" + String(vypTyp == 1 ? "stare_3V3" : vypTyp == 2 ? "nove_GND" : "nezname"); out(t); return true; }
  if (k == "zapojeni") {   // v33: zapojeni 1|2 – uloží a restartuje
    if (v == "auto") { zapojeniUloz(0); out("OK zapojeni=auto – restartuji"); delay(300); NVIC_SystemReset(); }
    if (v == "1" || v == "2") { if (!zapojeniUloz(v[0] - '0')) { out("CHYBA zapis"); return true; }
      out("OK zapojeni=" + v + " – restartuji"); delay(300); NVIC_SystemReset(); }
    out("P zapojeni=" + String(zapojeni) + (zapUlozeno ? " (zjisteno pri prvnim startu a ulozeno)" : zapRezim ? " (vynuceno)" : " (automaticky)") + (zapojeni == 2 ? " (piezo D1-D0, tlacitko D9-D10, vypinac D4-D5, spinac spouste D7-D8)" : " (piezo D1-GND, tlacitko D2-GND, vypinac D3, spinac spouste D0-GND)")); return true; }
  if (k == "denik") { if (v == "smaz") { InternalFS.remove(DENIK); out("J smazano"); return true; }   // v46
    LfsFile f(InternalFS); if (!f.open(DENIK, FILE_O_READ)) { out("J (prazdny)"); out("J konec"); return true; }
    String l = ""; char c; while (f.read(&c, 1) == 1) { if (c == '\n') { out("J " + l); l = ""; hlidej(); } else if (l.length() < 200) l += c; }
    f.close(); if (l.length()) out("J " + l); out("J konec"); return true; }
  if (k == "hwzive") { hwZiveDo = millis() + 120000; return true; }   // v48: web má Servis otevřený → prodloužit živé změny přes Bluetooth (bez nového měření)
  if (k == "diag" || k == "hw") { hwZiveDo = millis() + 120000;   // v42: web má panel otevřený → 2 min posílat změny i přes Bluetooth
    if (v == "znovu" && !nahrava) { hwZmer(); zapojeniNastav(); } out(hwText()); return true; }   // v34: co deska vidí na pinech
  if (k == "pamet_znovu") { if (nahrava) ukonciZaznam(); flashOK = false; pametInit(); out(stavText()); return true; }   // v28: znovu nastartovat paměťový čip
  if (k == "piezo_test") { hlasStop();   // test frekvenční charakteristiky pieza: nahrát telefonem a porovnat hlasitost
    if (v == "plynule") { out("P prebeh 1000-8000 Hz za 8 s"); for (int f = 1000; f <= 8000; f += 50) { hlidej(); tone(PIEP, f); delay(57); } noTone(PIEP); }
    else { out("P tony 1000-8000 Hz po 500 Hz, 0,4 s + pauza 0,25 s");
      for (int f = 1000; f <= 8000; f += 500) { hlidej(); out("P ton " + String(f) + " Hz"); tone(PIEP, f); delay(400); noTone(PIEP); delay(250); } }
    noTone(PIEP); tichoDo = millis() + 300; out("P konec testu"); return true; }
  if (k == "rezim" && (v == "doma" || v == "strelnice")) { rezimNastav(v == "doma" ? 0 : 1); out(rezimText()); return true; }   // číselné „rezim N“ = detekce rány (nastavení spouště)
  if (k == "hlas" || k == "hodnoceni") { if (v.length()) { if (k == "hlas") hlasZap = v.toInt() ? 1 : 0; else { hodnZap = v.toInt() ? 1 : 0; gyroNastav(); }
                         if (!hlasUloz()) { out("CHYBA ulozeni"); return true; } } out(hlasText()); return true; }
  if (k == "rekni") { int i = v.toInt(); if (i < 0 || i >= HLASEK) { String t = "? rekni=0.." + String(HLASEK - 1) + ":"; for (int j = 0; j < HLASEK; j++) t += " " + String(j) + "=" + HLASKY[j].jm; out(t); return true; }
                      uint8_t z = hlasZap; hlasZap = 1; hlas(i); hlasZap = z; out(String("OK rikam ") + HLASKY[i].jm); return true; }
  if (k == "klavesa") { if (!v.length()) { out(String("K klavesa=") + klNazev); return true; }
                        if (!klavesaNastav(v)) { out("? klavesa: a-z 0-9 mezernik enter f1-f12 mys mys2 hlasitost+ hlasitost-"); return true; }
                        out(klavesaUloz() ? String("K klavesa=") + klNazev : String("CHYBA ulozeni")); return true; }
  if (k == "usinani") { if (v.length()) { usinMin = constrain(v.toInt(), 0, 240); usinUloz(); posledniPohyb = millis(); }
                        out("U usin=" + String(usinMin)); return true; }
  if (k == "nabijeni") { if (v.length()) { nabMa = v.toInt() <= 50 ? 50 : 100; nabijeniNastav(); if (!nabijeniUloz()) { out("CHYBA ulozeni"); return true; } }
                         out("B nab=" + String(nabMa)); return true; }
  if (k == "blikni") { blikniDo = millis() + 4000; out("OK blikam"); return true; }
  if (k == "odpojit_vse") { for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (Bluefruit.connected(h)) Bluefruit.disconnect(h); out("OK odpojeno"); return true; }
  if (k == "smazat_pary") { Bluefruit.Periph.clearBonds(); out("OK pary smazany"); delay(200); NVIC_SystemReset(); return true; }
  if (k == "restart") { out("OK restart"); delay(200); NVIC_SystemReset(); return true; }
  if (k == "jmeno") { String n; for (unsigned i = 0; i < v.length() && n.length() < 20; i++) { char c = v[i]; if (c >= 32 && c < 127 && c != '|') n += c; }
                      n.trim(); out(jmenoUloz(n) ? "OK jmeno ulozeno, plati po restartu: Skeet " + (n.length() ? n : String("Trigger ...")) : "CHYBA ulozeni"); return true; }
  if (k == "zaznam")        { cfg2.zaznam = constrain(v.toInt(), 0, 2); gyroNastav(); }
  else if (k == "program")  { cfg2.program = constrain(v.toInt(), 0, 12); }   // v32: 10 pistole, 11 puška, 12 PDW/samopal
  else if (k == "prah_rana_g")   cfg2.prahRanaG = constrain(v.toFloat(), 0.5f, 16.0f);
  else if (k == "prah_rana_mic") cfg2.prahRanaMic = constrain(v.toInt(), 300, 32767);
  else if (k == "test_rana") { if (!cfg2.zaznam || !cfg2.bezi || imuStav != 0) { out("? zaznam neni spusteny (START)"); return true; }
                              rana(millis()); out("OK test – zaznam se ulozi za 1,5 s"); return true; }
  else if (k == "vychozi2") { cfg2 = VYCHOZI2; gyroNastav(); }
  else if (k == "cas")      { uint32_t u = (uint32_t)strtoul(v.c_str(), nullptr, 10); if (u > 1600000000UL) unixZaklad = u - millis() / 1000; out(stavText()); return true; }
  else if (k == "nova_polozka") { polozka++; krok = 0; out(stavText()); return true; }
  else if (k == "zaznamy")  { Hlav h; for (uint16_t i = 0; i < nZaz; i++) if (hlavicka(i, h))
                                out("Z " + String(i) + " krok=" + String(h.krok) + " polozka=" + String(h.polozka) + " program=" + String(h.program)
                                    + " ran=" + String(h.nRan) + " vz=" + String(h.nVz) + " unix=" + String(h.unix0) + " up=" + String(h.up0));
                              out("Z konec " + String(nZaz)); return true; }
  else if (k == "poslat")   { posliZaznam(v.toInt()); return true; }
  else if (k == "smazat_zaznamy") { Hlav h; uint16_t i = 0; while (i < slotu && (i < nZaz || hlavicka(i, h))) { hlidej(); slotSmaz(i++); }
                              nZaz = 0; krok = 0; out("OK smazano"); out(stavText()); return true; }
  else if (k == "predvolby"){ for (int i = 0; i < PREDVOLEB; i++) if (pv[i].nazev[0]) out(pvText(i)); out("P konec"); return true; }
  else if (k == "predvolba_uloz") { int sp = v.indexOf(' '); int i = (sp < 0 ? v : v.substring(0, sp)).toInt(); String n = sp < 0 ? "" : v.substring(sp + 1);
                              n.replace("|", "/"); n.trim(); if (!n.length()) n = "Predvolba " + String(i + 1);
                              if (i < 0 || i >= PREDVOLEB) { out("? predvolba 0-5"); return true; }
                              memset(pv[i].nazev, 0, 16); strncpy(pv[i].nazev, n.c_str(), 15); pv[i].c = cfg; pv[i].c2 = cfg2; pv[i].c2.predvolba = i;
                              cfg2.predvolba = i; out(pvUloz() && cfg2Uloz() ? "OK predvolba ulozena" : "CHYBA ulozeni"); out(pvText(i)); return true; }
  else if (k == "predvolba") { int i = v.toInt(); if (i < 0 || i >= PREDVOLEB || !pv[i].nazev[0]) { out("? prazdna predvolba"); return true; }
                              cfg = pv[i].c; cfg.magic = VYCHOZI.magic; cfg2 = pv[i].c2; cfg2.magic = VYCHOZI2.magic; cfg2.predvolba = i;
                              gyroNastav(); out(cfgUloz() && cfg2Uloz() ? "OK predvolba " + String(pv[i].nazev) : "CHYBA ulozeni");
                              out(cfgText()); out(cfg2Text()); return true; }
  else if (k == "predvolba_smaz") { int i = v.toInt(); if (i >= 0 && i < PREDVOLEB) { memset(&pv[i], 0, sizeof pv[i]); pvUloz(); if (cfg2.predvolba == i) cfg2.predvolba = 255; }
                              out("P konec"); return true; }
  else return false;
  out(cfg2Text()); return true;
}

// ---------- ZÁMEK PRO CIZÍ (verze 25) ----------
String zamekPin = ""; const char* ZAM_SOUBOR = "/zamek.txt";
void zamekNacti(){ LfsFile f(InternalFS); char b[12] = {0}; if (f.open(ZAM_SOUBOR, FILE_O_READ)) { int n = f.read(b, 10); f.close(); if (n > 0) { b[n] = 0; zamekPin = String(b); zamekPin.trim(); } } }
bool zamekUloz(){ InternalFS.remove(ZAM_SOUBOR); if (!zamekPin.length()) return true; LfsFile f(InternalFS); if (!f.open(ZAM_SOUBOR, FILE_O_WRITE)) return false; f.write((const uint8_t*)zamekPin.c_str(), zamekPin.length()); f.close(); return true; }
uint32_t fnv(const String& t){ uint32_t h = 2166136261UL; for (unsigned i = 0; i < t.length(); i++) { h ^= (uint8_t)t[i]; h *= 16777619UL; } return h; }
bool prodejniKod(const String& t){ return fnv(t) == fnv(String(19061974L)) ; }
bool odemceno(uint8_t zdroj){ return !zamekPin.length() || (zdroj == 1 ? odemcenoBle : odemcenoUsb); }
String zamekText(uint8_t zdroj){ return String("L zamek=") + (zamekPin.length() ? 1 : 0) + " odemceno=" + (odemceno(zdroj) ? 1 : 0); }
// vrací true, když příkaz vyřídil zámek (nebo ho zamčená spoušť odmítla)
bool zamekPrikaz(const String& k, const String& v, uint8_t zdroj){
  if (k == "odemkni") { bool ok = zamekPin.length() && (v == zamekPin || prodejniKod(v)); if (ok || !zamekPin.length()) { if (zdroj == 1) odemcenoBle = true; else odemcenoUsb = true; }
                        out(ok || !zamekPin.length() ? zamekText(zdroj) : String("L spatny PIN")); return true; }
  if (k == "zamek") { if (!v.length()) { out(zamekText(zdroj)); return true; }
                      if (!odemceno(zdroj)) { out("L zamceno – nejdriv odemkni PIN"); return true; }
                      bool dobre = v.length() >= 4 && v.length() <= 8; for (unsigned i = 0; i < v.length(); i++) if (!isDigit(v[i])) dobre = false;
                      if (!dobre) { out("? zamek: PIN 4 az 8 cislic"); return true; }
                      zamekPin = v; if (zdroj == 1) odemcenoBle = true; else odemcenoUsb = true; out(zamekUloz() ? zamekText(zdroj) : String("CHYBA ulozeni")); return true; }
  if (k == "zamek_zrusit") { if (!odemceno(zdroj)) { out("L zamceno – nejdriv odemkni PIN"); return true; }
                             zamekPin = ""; out(zamekUloz() ? zamekText(zdroj) : String("CHYBA ulozeni")); return true; }
  if (!odemceno(zdroj) && k != "stav") { out("L zamceno – odemkni PIN"); return true; }
  return false; }

void prikaz(String r, uint8_t zdroj){
  zdrojPrikazu = zdroj;
  r.trim(); if (!r.length()) return;
  int sp = r.indexOf(' '); String k = sp<0 ? r : r.substring(0,sp); String v = sp<0 ? "" : r.substring(sp+1); v.trim();
  if (zamekPrikaz(k, v, zdroj)) { zdrojPrikazu = 0; return; }
  if (prikaz2(k, v)) { zdrojPrikazu = 0; return; }
  if      (k == "info")     {}
  else if (k == "prah_g")   cfg.prahG   = constrain(v.toFloat(), 0.5f, 30.0f);
  else if (k == "prah_mic") cfg.prahMic = constrain(v.toInt(), 100, 32767);
  else if (k == "rezim")    cfg.rezim   = constrain(v.toInt(), 0, 3);
  else if (k == "soubeh")   cfg.soubeh  = constrain(v.toInt(), 5, 500);
  else if (k == "blokace")  cfg.blokace = constrain(v.toInt(), 50, 2000);
  else if (k == "vychozi")  cfg = VYCHOZI;
  else if (k == "ulozit")   out(cfgUloz() && cfg2Uloz() ? "OK ulozeno" : "CHYBA ulozeni");
  else if (k == "stream")   stream = v.toInt() != 0;
  else { out("? neznamy prikaz: " + k); zdrojPrikazu = 0; return; }
  out(cfgText());
  if (zdroj == 1 || k == "info") out(cfg2Text());
  zdrojPrikazu = 0;
}
String bufUsb, bufBle;
void ctiPrikazy(){
  while (Serial.available()) { char c = Serial.read();
    if (c=='\n'||c=='\r') { prikaz(bufUsb, 0); bufUsb=""; } else if (bufUsb.length()<60) bufUsb += c; }
  while (bleuart.available()) { char c = (char)bleuart.read();
    if (c=='\n'||c=='\r') { prikaz(bufBle, 1); bufBle=""; } else if (bufBle.length()<60) bufBle += c; }
}

// před úplným spánkem odpojit vše, co by dál bralo proud: akcelerometr (napájený z pinu), mikrofon (napájený z pinu),
// sběrnici I2C (přes pull-upy by akcelerometr „žil“ dál) a paměť QSPI (příkaz deep power-down). Jinak by se baterka za pár dní vybila.
void vsechnoVypnout(){
  PDM.end();
#ifdef PIN_PDM_PWR
  digitalWrite(PIN_PDM_PWR, LOW);
#endif
#if WIRE_INTERFACES_COUNT > 1
  Wire1.end();   // v38: interní sběrnice akcelerometru (D4/D5 = Wire se nepoužívá, tam je vypínač)
#endif
#ifdef PIN_LSM6DS3TR_C_POWER
  { uint32_t pin = g_ADigitalPinMap[PIN_LSM6DS3TR_C_POWER]; nrf_gpio_pin_clear(pin); nrf_gpio_cfg_default(pin); }
#endif
#if POUZIT_QSPI
  // v29: paměťový čip se už neuspává (0xB9) – riziko zaseknutí, když baterka nikdy neodpojí napájení
#endif
  digitalWrite(LED_BLUE, HIGH); digitalWrite(LED_GREEN, HIGH); digitalWrite(LED_RED, HIGH);
  noTone(PIEP);
}
String hwText(){   // v34: H zap=2 rezim=auto piezo=D1-D0 tl=volne vyp=ZAP sps=volne chyby=… upoz=…
  bool tl = digitalRead(TLAC) == LOW || (TL2 >= 0 && digitalRead(TL2) == LOW), sp = digitalRead(SPS) == LOW, vv = vypinacVyp();
  String r = String("H zap=") + zapojeni + " rezim=" + (zapUlozeno ? String("ulozeno") : zapRezim ? String(zapRezim) : String("auto")) + " piezo=" + hw.piezo + " pz_us=" + hw.pzGnd + "/" + hw.pzD0 + "/" + hw.pz23;
  r += String(" tl=") + (tl ? "stisknuto" : "volne") + " tl_pin=" + (zapojeni == 2 ? "D9-D10" : "D2-GND");
  r += String(" vyp=") + (vv ? "VYP" : "ZAP") + " vyp_pin=" + (zapojeni == 2 ? "D4-D5" : "D3") + " vyp_typ=" + (vypTyp == 1 ? "3V3" : vypTyp == 2 ? "GND" : "?");
  r += String(" sps=") + (sp ? "sepnuto" : "volne") + " sps_pin=" + (zapojeni == 2 ? "D7-D8" : "D0-GND") + " sps_videl=" + (spsVidel ? 1 : 0);
  String rl = ""; const char* nm[] = {"D0","D1","D2","D3","D4","D5","D6","D7","D8","D9","D10"};
  for (int p : HW_PINY) rl += String(nm[p]) + ":" + (hw.rail[p] == 1 ? "G" : hw.rail[p] == 2 ? "V" : "-") + ";";
  r += " start=" + rl + " par=" + (hw.par910 ? "9A" : "") + (hw.par45 ? "45" : "") + (hw.par78 ? "78" : "");
  if (hw.chyby.length()) r += " chyby=" + hw.chyby; if (hw.upoz.length()) r += " upoz=" + hw.upoz;
  return r; }
void hwHlidej(uint32_t now){   // změna stavu → hned řádek H (ať web ukazuje živě)
  static uint32_t t = 0; static int8_t ptl = -1, psp = -1, pvv = -1; if (now - t < 60) return; t = now;
  int8_t a = digitalRead(TLAC) == LOW || (TL2 >= 0 && digitalRead(TL2) == LOW), b = digitalRead(SPS) == LOW, c = vypinacVyp();
  if (a != ptl || b != psp || c != pvv) { bool prvni = ptl < 0; ptl = a; psp = b; pvv = c; if (!prvni) hwHlas(hwText()); } }
void setup() {
  // v43: hned po startu krátce bíle bliknout – je vidět, že program vůbec běží (i na baterce)
  pinMode(LED_BLUE, OUTPUT); pinMode(LED_GREEN, OUTPUT); pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_RED, LOW); digitalWrite(LED_GREEN, LOW); digitalWrite(LED_BLUE, LOW); delay(80); digitalWrite(LED_RED, HIGH); digitalWrite(LED_GREEN, HIGH); digitalWrite(LED_BLUE, HIGH);
  Serial.begin(115200); resetZjisti(); startPocitadlo(); wdtStart();
  InternalFS.begin(); zapojeniNacti(); if (!nouzovy) hwZmer(); else hw.upoz = "nouzovy_start"; zapojeniNastav(); cfgNacti(); cfg2Nacti(); pvNacti(); jmenoNacti(); klavesaNacti(); nabijeniNacti(); usinNacti(); poklepNacti(); hlasNacti(); zamekNacti(); rezimNacti(); hidZap = rezim == 0; posledniPohyb = millis();
  pinMode(LED_BLUE, OUTPUT); pinMode(LED_GREEN, OUTPUT); pinMode(LED_RED, OUTPUT); pinMode(TLAC, INPUT_PULLUP);
  digitalWrite(LED_BLUE, HIGH); digitalWrite(LED_GREEN, HIGH); digitalWrite(LED_RED, HIGH);
  pinMode(VYPINAC, INPUT_PULLUP); delay(5); vypTypNacti();
  // v51: hned po zapnutí z USB deska napětí na USB ještě „nevidí“ (ukázal deník: usnula s USB a USB ji pak už neprobudilo,
  //      protože budí jen nové PŘIPOJENÍ). Proto USB hlídat ještě 0,5 s; když se objeví, deska zůstane vzhůru.
  bool usbPriStartu = usbNapajeni(); for (int i = 0; i < 25 && !usbPriStartu; i++) { delay(20); usbPriStartu = usbNapajeni(); }
  if (vypinacVyp() && !usbPriStartu) {   // přepínač na VYPNUTO na baterce → 3× červeně a spát (v36: s USB zůstane vzhůru – Servis ho uvidí)
    for (int i = 0; i < 3; i++) { digitalWrite(LED_RED, LOW); delay(120); digitalWrite(LED_RED, HIGH); delay(120); }
    if (usbNapajeni()) { denik(String("START ") + resetDuvod + " – vypinac VYP, ale prislo USB → zustavam vzhuru" + stavDeniku()); NVIC_SystemReset(); }
    denik(String("START ") + resetDuvod + " -> SPANEK (vypinac VYP)" + stavDeniku());
    spanekBuzeni();   // v46: probudí i tlačítko, nejen vypínač
    NRF_POWER->SYSTEMOFF = 1; while (1) {} }
  if (!vypinacVyp()) { for (int i = 0; i < 2; i++) { digitalWrite(LED_GREEN, LOW); delay(150); digitalWrite(LED_GREEN, HIGH); delay(150); } }   // v36: vypínač ZAPNUTO = 2× zeleně

#ifdef PIN_LSM6DS3TR_C_POWER
  { // napájení akcelerometru z GPIO v režimu "high drive", jinak čip nenaběhne
    uint32_t pin = g_ADigitalPinMap[PIN_LSM6DS3TR_C_POWER];
    nrf_gpio_cfg(pin, NRF_GPIO_PIN_DIR_OUTPUT, NRF_GPIO_PIN_INPUT_DISCONNECT, NRF_GPIO_PIN_NOPULL, NRF_GPIO_PIN_H0H1, NRF_GPIO_PIN_NOSENSE);
    nrf_gpio_pin_set(pin); delay(50);
  }
#else
  imuStav = -50;   // pin pro napájení akcelerometru není v této desce definován
#endif
  if (imuStav != -50) imuInit();
  if (imuStav != 0) { SER.println("Akcelerometr nenalezen!"); digitalWrite(LED_RED, LOW); }
  gyroNastav();

#ifdef PIN_PDM_PWR
  pinMode(PIN_PDM_PWR, OUTPUT); digitalWrite(PIN_PDM_PWR, HIGH); delay(10);
#endif
  PDM.onReceive(onPDMdata);
  PDM.setBufferSize(128);   // 64 vzorků = 4 ms (výchozí 512 B = 16 ms čekání na blok)
  PDM.setGain(20);
  if (!PDM.begin(1, 16000)) { SER.println("Mikrofon nenalezen!"); digitalWrite(LED_RED, LOW); }

  pametInit();
  batInit();
  // stejně jako verze 8, se kterou se iPhone připojoval: větší šířka pásma + 3 spojení (Quest + telefon + rezerva)
  Bluefruit.configPrphBandwidth(BANDWIDTH_MAX);
  bool bleOk = Bluefruit.begin(3, 0);
  if (!bleOk) { SER.println("CHYBA: Bluetooth se nespustil (Bluefruit.begin)"); }
  Bluefruit.autoConnLed(false);   // modrou LED řídí program
  Bluefruit.setTxPower(4);
  Bluefruit.setName(plneJmeno);
  Bluefruit.Periph.setConnInterval(6, 12);   // 7,5–15 ms: klávesa se dostane do brýlí dřív
  Bluefruit.Periph.setConnectCallback(priPripojeni);
  Bluefruit.Periph.setDisconnectCallback(priOdpojeni);
  Bluefruit.Security.setPairCompleteCallback(parovaniHotovo);   // nepovedené párování = stará paměť párů → smazat, další pokus projde
  bledis.setManufacturer("SK Cil"); bledis.setModel("Skeet Trigger"); bledis.begin();
  blebas.begin(); batMer(); blebas.write(batPct < 0 ? 100 : batPct);
  if (hidZap) blehid.begin();
  bleuart.begin();
  startAdv();
  SER.print(plneJmeno); SER.println(" pripraven – sparujte v Questu");
  barvaDo = millis() + 3000;   // po zapnutí 3 s ukázat barvou stav baterky
  hlasPripraven = 1; hlasUsb = usbNapajeni();
  rezimAplikuj(); pipni(rezim == 0 ? 1 : 2, 3000, 120);
  if (imuStav != 0) zvuk(H_CHYBA_SENZORU); hlas(rezim == 0 ? H_DOMA : H_STRELNICE);
  denik(String("START ") + resetDuvod + " budil=" + String(budilP0, HEX) + "/" + String(budilP1, HEX) + " hlidac=" + (wdtZap ? 1 : 0) + stavDeniku());
}

uint32_t posledniTep = 0;
void tep(){   // klávesa F13–F23 nese stav baterky po 10 %, F24 = napájeno z USB (verze 18); nic nepíše
  if (!usbNapajeni() && batPct < 0) return;
  uint8_t key = usbNapajeni() ? 0x73 : 0x68 + (uint8_t)((batPct + 5) / 10);   // F13 = 0x68 … F23 = 0x72, F24 = 0x73
  hidReport(key); delay(8); hidRelease();
}
uint32_t posledniStream = 0; float accMaxS = 0; int micMaxS = 0;
void loop() {
  hlidej();
  if (!wdtZap && millis() > 5000 && !usbNapajeni()) { wdtStart(); if (wdtZap) denik("hlidac zapnut (bez USB)"); }   // v46: hlídač i když deska startovala na USB
  { static bool ok10 = false; if (!ok10 && millis() > 10000) { ok10 = true; uint8_t sd = 0; sd_softdevice_is_enabled(&sd); if (sd) sd_power_gpregret_clr(1, 0x0F); else NRF_POWER->GPREGRET2 &= 0xF0; } }   // v39: s běžícím Bluetooth jen přes SoftDevice (přímý zápis do POWER = pád za 10 s po startu!)
  { static uint32_t vypOd = 0, vypT = 0; if (millis() - vypT < 20) {} else if (vypT = millis(), vypinacVyp()) { if (!vypOd) vypOd = millis(); else if (millis() - vypOd > 80 && !usbNapajeni()) vypnoutUplne("vypinac"); } else vypOd = 0; }   // přepínač na VYPNUTO
  ctiPrikazy();
  // ráz = velikost změny vektoru zrychlení oproti měření před ≥0,6 ms (akcelerometr měří 1666×/s)
  static float px = 0, py = 0, pz = 0; static uint32_t pT = 0; static bool prvni = true;
  float x = px, y = py, z = pz, raz = 0;
  uint32_t us = micros();
  { static uint16_t chybIMU = 0; static uint32_t imuPokus = 0;   // v37: akcelerometr přestal odpovídat → znovu nastartovat (max 1× za 5 s)
    if (imuStav == 0 && us - pT >= 600 && !imuAccel(x, y, z)) { pT = us; if (++chybIMU > 50) { chybIMU = 0; imuStav = -2; } }
    if (imuStav == -2 && millis() - imuPokus > 5000) { imuPokus = millis(); imuBus = nullptr; imuInit(); if (imuStav == 0) { gyroNastav(); outObe("E IMU znovu nastartovan"); } else imuStav = -2; } }
  if (imuStav == 0 && us - pT >= 600 && imuAccel(x, y, z)) {
    if (!prvni) raz = sqrtf((x-px)*(x-px) + (y-py)*(y-py) + (z-pz)*(z-pz));
    px = x; py = y; pz = z; pT = us; prvni = false;
  }
  if (raz > accMax05) accMax05 = raz;
  if (raz > accMaxS) accMaxS = raz;
  if (micSpicka > micMaxS) micMaxS = micSpicka;
  uint32_t now = millis();
  bleLogy();
  if (smazatPary) { smazatPary = false; Bluefruit.Periph.clearBonds(); outObe("E PAROVANI_SELHALO pary smazany"); }
  if (raz > cfg.prahG) accCasPrahu = now;
  if (hlasMluvi() || (int32_t)(tichoDo - now) > 0) { micCasPrahu = 0; ranaMicT = 0; accCasPrahu = 0; ranaAccT = 0; raz = 0; }   // vlastní řeč/pípnutí/stisk tlačítka není výstřel
  poklepKrok(raz, now); tlacitkoKrok(now); hwHlidej(now);
  { // v33: spínač pod spouští – přesný okamžik zlomu; sepnutí = LOW, odrušení 5 ms
    static bool spsDole = false; static uint32_t spsZmena = 0; bool dole = digitalRead(SPS) == LOW;
    if (dole != spsDole) { if (!spsZmena) spsZmena = now; else if (now - spsZmena >= 5) { spsDole = dole; spsZmena = 0;
        if (dole) { spsVidel = true; posledniPohyb = now; if (!hlasMluvi() && cfg2.zaznam == 0) tone(PIEP, 2500, 15);
          if (cfg2.zaznam != 1 && now - posledniVystrel > cfg.blokace) vystrel("spinac");
          if (cfg2.bezi && imuStav == 0 && (posledniRanaT == 0 || now - posledniRanaT > minMezeraRan()) && cfg2.zaznam != 2) rana(now); } } }
    else spsZmena = 0; }
  hlasKrok(); hodnoceniKrok(now); hlasHlidej(now);

  // ---- VR spoušť (beze změny; v režimu "jen záznam" vypnutá) ----
  if (cfg2.zaznam != 1 && now - posledniVystrel > cfg.blokace) {
    bool acc = accCasPrahu && now - accCasPrahu <= cfg.soubeh;
    bool mic = micCasPrahu && now - micCasPrahu <= cfg.soubeh;
    if      (cfg.rezim == 0 && accCasPrahu == now) vystrel("raz");
    else if (cfg.rezim == 1 && mic)                { vystrel("cvak"); micCasPrahu = 0; }
    else if (cfg.rezim == 2 && acc && mic)         { vystrel("raz+cvak"); accCasPrahu = 0; micCasPrahu = 0; }
    else if (cfg.rezim == 3 && (accCasPrahu == now || mic)) {   // rychlý: první signál hned
      prvniSignal = accCasPrahu == now ? 1 : 2; bool obe = acc && mic; vystrel(obe ? "raz+cvak" : prvniSignal == 1 ? "raz" : "cvak");
      cekaPotvrzeni = obe ? 0 : now; if (obe) prvniSignal = 0; if (prvniSignal == 2) micCasPrahu = 0; }
  }
  if (cekaPotvrzeni) {   // druhý signál (do „soubeh“ ms) jen potvrzuje, že to byla spoušť
    bool druhy = prvniSignal == 1 ? (micCasPrahu && micCasPrahu >= cekaPotvrzeni) : (accCasPrahu && accCasPrahu >= cekaPotvrzeni);
    if (druhy) { SER.println("E POTVRZENO"); cekaPotvrzeni = 0; micCasPrahu = 0; accCasPrahu = 0; }
    else if (now - cekaPotvrzeni > cfg.soubeh) { nepotvrzeno++; SER.println(prvniSignal == 1 ? "E NEPOTVRZENO jen raz (zvedni prah_g?)" : "E NEPOTVRZENO jen cvak (zvedni prah_mic?)"); cekaPotvrzeni = 0; }
  }
  if (pustitV && (int32_t)(now - pustitV) >= 0) { pustitV = 0; pustitKlavesu(); }

  // ---- záznam ze střelnice ----
  if (cfg2.zaznam && cfg2.bezi && imuStav == 0) {
    if ((int32_t)(now - dalsiVz) >= 0) {
      dalsiVz += PERIODA; if ((int32_t)(now - dalsiVz) > 100) dalsiVz = now + PERIODA;
      posledniVzT = now; zaznamVzorek(px, py, pz);
    }
    if (raz > cfg2.prahRanaG) ranaAccT = now;
    if (micSpicka > cfg2.prahRanaMic) ranaMicT = now;
    if (ranaAccT && ranaMicT && now - ranaAccT <= 40 && now - ranaMicT <= 40 && (posledniRanaT == 0 || now - posledniRanaT > minMezeraRan())) {
      rana(ranaAccT); ranaAccT = 0; ranaMicT = 0;
    }
    if (nahrava && (now - posledniRanaT > PO_RANE_MS || rec.h.nVz >= MAXV)) ukonciZaznam();
  }

  if (now - posledniVystrel > 80 && (int32_t)(now - zelenaDo) > 0) digitalWrite(LED_GREEN, HIGH);
  if (cervenaDo && (int32_t)(now - cervenaDo) > 0) { digitalWrite(LED_RED, HIGH); cervenaDo = 0; }
  // LED: modrá trvale = spárováno, modrá bliká 1× za s = hledá Quest; červené bliknutí = baterka pod 15 %
  bool modra = Bluefruit.connected() ? true : ((now % 1000) < 120);
  if ((int32_t)(blikniDo - now) > 0) {   // „blikni“: všechny LED rychle blikají, ať je poznat, která spoušť to je
    bool on = (now / 100) % 2; digitalWrite(LED_BLUE, on ? LOW : HIGH); digitalWrite(LED_RED, on ? HIGH : LOW); digitalWrite(LED_GREEN, on ? LOW : HIGH);
  } else {
    static bool poBliknuti = false;
    if (blikniDo && !poBliknuti) { digitalWrite(LED_RED, HIGH); digitalWrite(LED_GREEN, HIGH); poBliknuti = true; blikniDo = 0; }
    if (!blikniDo) poBliknuti = false;
    digitalWrite(LED_BLUE, modra ? LOW : HIGH);
  }
  { static bool vv = false; static uint32_t vt = 0; if (now - vt > 250) { vt = now; vv = usbNapajeni() && vypinacVyp(); }
    if (vv) digitalWrite(LED_RED, (now % 2000) < 120 ? LOW : HIGH); }   // v36: na USB s vypínačem VYPNUTO bliká červeně (neusne)
  if (!usbNapajeni() && batPct >= 0 && batPct < 15) digitalWrite(LED_RED, (now % 3000) < 150 ? LOW : HIGH);
  else if (cfg2.zaznam && nZaz >= slotu) digitalWrite(LED_RED, (now % 1000) < 100 ? LOW : HIGH);   // paměť plná
  if (cfg2.zaznam && cfg2.bezi && (int32_t)(now - zelenaDo) > 0 && now - posledniVystrel > 80 && (int32_t)(blikniDo - now) <= 0)
    digitalWrite(LED_GREEN, (now % 2000) < 40 ? LOW : HIGH);                                        // záznam běží: krátké zelené bliknutí každé 2 s
  else if (!usbNapajeni() && now > 8000 && (int32_t)(now - zelenaDo) > 0 && now - posledniVystrel > 80 && (int32_t)(blikniDo - now) <= 0)
    digitalWrite(LED_GREEN, (now % 5000) < 15 ? LOW : HIGH);                                        // v45: na baterce „žiju“ – mrknutí zeleně každých 5 s
  // barva baterky: zelená nad 70 %, žlutá (červená+zelená) 30–70 %, červená pod 30 %
  // ukáže se 3 s po zapnutí, po příkazu „baterka“ a s kabelem USB (nabíjení) každé 3 s na 0,3 s
  bool ukazBat = batPct >= 0 && (int32_t)(blikniDo - now) <= 0 && ((int32_t)(barvaDo - now) > 0 || (usbNapajeni() && (now % 3000) < 300));
  if (ukazBat) { digitalWrite(LED_RED, batPct < 70 ? LOW : HIGH); digitalWrite(LED_GREEN, batPct >= 30 ? LOW : HIGH); barvaSviti = true; }
  else if (barvaSviti) { digitalWrite(LED_RED, HIGH); digitalWrite(LED_GREEN, HIGH); barvaSviti = false; }
  if (now - posledniBat > 10000 || posledniBat == 0) { posledniBat = now; batMer();
    SER.println(batText());
    bool usb = usbNapajeni();
    if (!usb && batV > 2.5f && batV < 3.30f) { if (++nizkeBat >= 6) vypnoutUplne("baterka"); } else nizkeBat = 0; }
  if (raz > 0.3f || usbNapajeni()) posledniPohyb = now;
  if (usinMin && now - posledniPohyb > (uint32_t)usinMin * 60000UL && !nahrava) vypnoutUplne("necinnost");
  if (Bluefruit.connected() && now - posledniTep > 5000 && now - posledniVystrel > 500) { posledniTep = now; tep(); }

  if (stream && now - posledniStream >= 40) {   // 25× za sekundu pro stránku nastavení
    posledniStream = now;
    SER.print("D "); SER.print(accMaxS, 2); SER.print(" "); SER.println(micMaxS);
    accMaxS = 0; micMaxS = 0;
  }
  if (!stream && now - posledniVypis > 500) {
    posledniVypis = now;
    SER.print(plneJmeno); SER.print("  BLE spojeni "); SER.print(Bluefruit.connected()); SER.print("/3");
    for (uint16_t h = 0; h < BLE_MAX_CONNECTION; h++) if (Bluefruit.connected(h)) { char jm[24] = {0}; BLEConnection* c = Bluefruit.Connection(h); (void)c;   // jméno protistrany NEČÍST – je to dotaz do telefonu uprostřed jeho připojování a telefon pak spojení ukončí
      SER.print(" ["); SER.print(jm[0] ? jm : "?"); SER.print(bleuart.notifyEnabled(h) ? " aplikace]" : " klavesnice]"); }
    SER.print("  imu="); SER.print(imuStav == 0 ? "OK" : (imuStav == -50 ? "BEZ-NAPAJENI" : "CHYBA"));
    SER.print("("); SER.print(imuKde); SER.print(") who W1:"); SER.print(who[0],HEX); SER.print("/"); SER.print(who[1],HEX);
    SER.print(" W0:"); SER.print(who[2],HEX); SER.print("/"); SER.print(who[3],HEX);
    SER.print("  x/y/z: "); SER.print(x,2); SER.print(" "); SER.print(y,2); SER.print(" "); SER.print(z,2);
    SER.print("   raz max: "); SER.print(accMax05, 2);
    SER.print(" g   mikrofon max: "); SER.print(micMax05);
    SER.print("   bat "); SER.print(batV, 2); SER.print(" V "); SER.print(batPct); SER.print(" %");
    SER.print("   zaznam "); SER.print(cfg2.zaznam); SER.print(" "); SER.print(nZaz); SER.print("/"); SER.print(slotu); SER.print(pametTyp);
    SER.print("   | "); SER.println(cfgText());
    accMax05 = 0; micMax05 = 0;
  }
}
