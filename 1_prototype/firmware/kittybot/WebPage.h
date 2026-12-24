#pragma once
#include "config.h"

// The remote control page. Everything is in here: no fonts, scripts or pictures from the
// internet, so it also works in the cat's own network.
// The page takes its language from <html lang>, which follows KITTYBOT_LANG_DE.
const char WEB_PAGE[] = "<!DOCTYPE html><html lang=\"" TXT("en", "de") "\">" R"HTML(
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0b1518">
<link rel="icon" href="data:,">
<title>KittyBot</title>
<style>
:root{--bg:#0b1518;--card:#14242a;--line:#28434b;--text:#e9f6f5;--dim:#9dbbbd;--neon:#1fe5cb;--red:#e5383b;color-scheme:dark}
*{box-sizing:border-box;margin:0}
[hidden]{display:none!important}
body{background:var(--bg);color:var(--text);font:16px/1.35 system-ui,sans-serif;min-height:100dvh;
 padding:max(14px,env(safe-area-inset-top)) 16px max(16px,env(safe-area-inset-bottom));
 -webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
main,form{max-width:400px;margin:0 auto;display:grid;gap:14px}
header{display:flex;align-items:center;gap:12px}
svg.cat{width:52px;height:46px;flex:none}
h1{font-size:23px;line-height:1.2}
#info{color:var(--dim);font-size:15px;font-variant-numeric:tabular-nums}
button,input{font:inherit;color:inherit;border-radius:12px;border:1px solid var(--line);background:var(--card);min-height:48px}
button{font-weight:600;cursor:pointer;touch-action:manipulation}
button:active,button.on{background:var(--neon);border-color:var(--neon);color:#04211d}
button:focus-visible,input:focus-visible{outline:3px solid var(--neon);outline-offset:2px}
button:disabled{opacity:.35;cursor:default;background:var(--card);border-color:var(--line);color:inherit}
#hint{min-height:44px;display:flex;align-items:center;justify-content:center;text-align:center;color:var(--dim);font-size:15px}
#hint.warn{color:#ffb35c}
#pad{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;touch-action:none}
#pad button{height:84px;touch-action:none;-webkit-touch-callout:none}
#pad svg{width:34px;height:34px;pointer-events:none;display:block;margin:auto}
#stop{background:var(--red);border-color:var(--red);color:#fff;font-size:19px;font-weight:800;padding:0}
#stop:active{background:#fff;color:#a3161a}
.row{display:flex;gap:8px}
.row>*{flex:1}
.set{display:grid;grid-template-columns:84px 1fr;gap:8px 12px;align-items:center}
.set>span{color:var(--dim);font-size:15px}
#speed{text-align:center;align-self:center;font-variant-numeric:tabular-nums;font-weight:600}
.moods button{padding:0;font-size:15px}
form{padding-top:14vh}
input{width:100%;padding:0 14px;user-select:text;-webkit-user-select:text}
form p{color:var(--dim)}
#wrong{color:#ffb35c;min-height:22px}
@media(orientation:landscape) and (max-height:520px){
 main{max-width:800px;grid-template-columns:1fr 1fr;gap:10px 24px}
 #left,#right{align-content:start}
 #pad button{height:72px}
}
#left,#right{display:grid;gap:14px}
</style>
</head>
<body>
<form id="login" hidden>
 <h1>KittyBot</h1>
 <p data-t="ask"></p>
 <input id="user" type="text" autocomplete="username" value="kittybot" hidden>
 <input id="pw" type="password" autocomplete="current-password" maxlength="63" required>
 <button data-t="enter"></button>
 <p id="wrong" role="alert"></p>
</form>
<main id="app" hidden>
 <div id="left">
 <header>
  <svg class="cat" viewBox="0 0 52 46" aria-hidden="true"><path d="M5 3l12 8h18l12-8v25c0 10-9 16-21 16S5 38 5 28z" fill="#f3f8f8"/><path d="M10 20h32v7c0 7-7 11-16 11s-16-4-16-11z" fill="#0b1518"/><circle cx="18" cy="26" r="5.5" fill="#1fe5cb"/><circle cx="34" cy="26" r="5.5" fill="#1fe5cb"/><path d="M18 21.5v9M34 21.5v9" stroke="#0b1518" stroke-width="2.4"/></svg>
  <div><h1 id="state">…</h1><p id="info"></p></div>
 </header>
 <div id="pad">
  <i></i><button data-d="w"><svg viewBox="0 0 24 24"><path d="M12 5l8 12H4z" fill="currentColor"/></svg></button><i></i>
  <button data-d="a"><svg viewBox="0 0 24 24"><path d="M5 12l12-8v16z" fill="currentColor"/></svg></button><button id="stop" data-t="stop"></button><button data-d="d"><svg viewBox="0 0 24 24"><path d="M19 12L7 20V4z" fill="currentColor"/></svg></button>
  <i></i><button data-d="s"><svg viewBox="0 0 24 24"><path d="M12 19L4 7h16z" fill="currentColor"/></svg></button><i></i>
 </div>
 <p id="hint" role="status"></p>
 </div>
 <div id="right">
 <div class="row"><button data-c="1" data-t="roam"></button><button data-c="0" data-t="sit"></button><button data-c="n" data-t="nap"></button></div>
 <div class="set">
  <span data-t="speed"></span><div class="row"><button data-c="-" data-a="slower">−</button><b id="speed"></b><button data-c="+" data-a="faster">+</button></div>
  <span data-t="temper"></span><button id="temper" data-c="t"></button>
  <span data-t="eyes"></span><div class="row moods"><button data-c="B" data-t="m1"></button><button data-c="C" data-t="m2"></button></div>
  <span></span><div class="row moods"><button data-c="D" data-t="m3"></button><button data-c="E" data-t="m4"></button></div>
 </div>
 </div>
</main>
<script>
const T = document.documentElement.lang === 'de' ? {
  ask:'Passwort aus der secrets.h', enter:'Anmelden', wrong:'Das Passwort stimmt nicht.', wait:'Kurz warten, dann noch einmal.',
  stop:'STOPP', roam:'Streunen', sit:'Sitzen', nap:'Schlafen', speed:'Tempo', temper:'Laune', eyes:'Augen',
  m1:'Normal', m2:'Fröhlich', m3:'Erschrocken', m4:'Müde', slower:'langsamer', faster:'schneller',
  w:'vorwärts', a:'links drehen', s:'rückwärts', d:'rechts drehen',
  hold:'Zum Fahren gedrückt halten', stopped:'Gestoppt. „Sitzen“ weckt die Katze wieder.',
  near:'Hindernis: vorwärts ist gesperrt', blind:'Kein Abstandssensor: vorwärts ist gesperrt',
  lost:'Keine Verbindung zur Katze', clear:'Weg frei', none:'kein Sensor'
} : {
  ask:'Password from secrets.h', enter:'Log in', wrong:'That password is not right.', wait:'Wait a moment, then try again.',
  stop:'STOP', roam:'Roam', sit:'Sit', nap:'Sleep', speed:'Speed', temper:'Temper', eyes:'Eyes',
  m1:'Normal', m2:'Happy', m3:'Surprised', m4:'Sleepy', slower:'slower', faster:'faster',
  w:'forward', a:'turn left', s:'backward', d:'turn right',
  hold:'Press and hold to drive', stopped:'Stopped. "Sit" wakes the cat up again.',
  near:'Obstacle: forward is blocked', blind:'No distance sensor: forward is blocked',
  lost:'No connection to the cat', clear:'Clear', none:'no sensor'
};
const REPEAT_MS = 120;
const $ = id => document.getElementById(id), all = q => document.querySelectorAll(q);
const sleep = ms => new Promise(r => setTimeout(r, ms));
all('[data-t]').forEach(e => e.textContent = T[e.dataset.t]);
all('[data-a]').forEach(e => e.ariaLabel = T[e.dataset.a]);
all('[data-d]').forEach(e => e.ariaLabel = T[e.dataset.d]);

let token = '';
try { token = localStorage.token || ''; } catch {}
let online = false, last = null, held = null, driving = false;

async function call(path, method, body) {
  const stop = new AbortController(), timer = setTimeout(() => stop.abort(), 1500);
  try {
    return await fetch(path, {method, body, headers: token ? {'X-KittyBot': token} : {}, signal: stop.signal});
  } finally { clearTimeout(timer); }
}

function show(loggedIn) {
  $('login').hidden = loggedIn; $('app').hidden = !loggedIn;
  if (!loggedIn) { held = null; token = ''; $('pw').focus(); }
}

async function cmd(c) {
  try {
    const r = await call('/api/cmd?c=' + encodeURIComponent(c), 'POST');
    if (r.status === 401) show(false);
  } catch { online = false; draw(); }
}

// Repeats the command while the button is held. The cat stops by itself when nothing comes.
async function drive(d) {
  held = d; draw();
  if (driving) return;
  driving = true;
  while (held) { await cmd(held); await sleep(REPEAT_MS); }
  if (token) await cmd('q');
  driving = false;
  if (held) drive(held);
}
function release(d) { if (!d || held === d) { held = null; draw(); } }
function stop() { release(); cmd('x'); }

function draw() {
  const s = last;
  all('[data-d]').forEach(b => {
    b.classList.toggle('on', held === b.dataset.d);
    b.disabled = !online || !s || s.stopped;
  });
  all('[data-c]').forEach(b => b.disabled = !online);
  if (!s) { $('state').textContent = 'KittyBot'; $('hint').textContent = online ? '' : T.lost; return; }
  $('state').textContent = s.state;
  $('info').textContent = (!s.sonar ? T.none : s.cm === 999 ? T.clear : s.cm + ' cm') + (s.volts ? ' · ' + s.volts.toFixed(2) + ' V' : '');
  $('speed').textContent = s.speed + ' %';
  $('temper').textContent = s.temper;
  ['B', 'C', 'D', 'E'].forEach((c, i) => document.querySelector(`[data-c=${c}]`).classList.toggle('on', s.mood === i + 1));
  const warn = !online ? T.lost : s.stopped ? T.stopped : !s.sonar ? T.blind : s.near ? T.near : '';
  $('hint').textContent = warn || T.hold;
  $('hint').classList.toggle('warn', !!warn);
}

async function poll() {
  for (;;) {
    if (token && !document.hidden) {
      try {
        const r = await call('/api/status', 'GET');
        if (r.status === 401) show(false);
        else if (r.ok) { last = await r.json(); online = true; if (last.stopped) held = null; }
      } catch { online = false; held = null; }
      draw();
    }
    await sleep(400);
  }
}

$('login').addEventListener('submit', async e => {
  e.preventDefault();
  $('wrong').textContent = '';
  try {
    token = '';
    const r = await call('/api/login', 'POST', $('pw').value);
    if (!r.ok) { $('wrong').textContent = r.status === 429 ? T.wait : T.wrong; return; }
    token = await r.text();
    try { localStorage.token = token; } catch {}
    $('pw').value = '';
    show(true);
  } catch { $('wrong').textContent = T.lost; }
});

all('[data-d]').forEach(b => {
  b.addEventListener('pointerdown', e => { e.preventDefault(); b.setPointerCapture(e.pointerId); drive(b.dataset.d); });
  ['pointerup', 'pointercancel', 'lostpointercapture'].forEach(n => b.addEventListener(n, () => release(b.dataset.d)));
  b.addEventListener('contextmenu', e => e.preventDefault());
});
all('[data-c]').forEach(b => b.addEventListener('click', () => cmd(b.dataset.c)));
$('stop').addEventListener('pointerdown', stop);
$('stop').addEventListener('click', e => { if (!e.detail) stop(); });  // keyboard only, a finger has fired already

const KEYS = {w:'w', a:'a', s:'s', d:'d', arrowup:'w', arrowleft:'a', arrowdown:'s', arrowright:'d'};
addEventListener('keydown', e => {
  if ($('app').hidden || e.ctrlKey || e.metaKey || e.altKey) return;
  if (e.key === ' ' || e.key === 'Escape') { e.preventDefault(); if (!e.repeat) stop(); return; }
  const d = KEYS[e.key.toLowerCase()];
  if (d) { e.preventDefault(); if (!e.repeat && online && last && !last.stopped) drive(d); }
});
addEventListener('keyup', e => { const d = KEYS[e.key.toLowerCase()]; if (d) release(d); });
addEventListener('blur', () => release());
document.addEventListener('visibilitychange', () => release());

show(!!token);
draw();
poll();
</script>
</body>
</html>
)HTML";
