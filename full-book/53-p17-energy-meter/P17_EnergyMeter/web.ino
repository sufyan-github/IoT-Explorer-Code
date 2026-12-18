// P17 – web.ino: ড্যাশবোর্ড (অধ্যায় ৪৬-এর মতো), রিলে, দাম, হিসাব শূন্য

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>শক্তি-মিটার</title>
<style>body{font-family:sans-serif;margin:12px;background:#f8fafc}
.c{display:inline-block;margin:4px;padding:8px 12px;border-radius:10px;
background:#fff;min-width:110px}b{font-size:1.5em;display:block}
canvas{width:100%;max-width:600px;background:#fff}input{width:70px}</style>
</head><body><h2>শক্তি-মিটার</h2>
<div class="c">ক্ষমতা<b id="w">--</b>ওয়াট</div>
<div class="c">বিদ্যুৎ<b id="ma">--</b>mA, <span id="v"></span> V</div>
<div class="c">শক্তি<b id="wh">--</b>Wh (<span id="sb"></span>% স্ট্যান্ডবাইয়ে)</div>
<div class="c">এই হারে মাসে<b id="tk">--</b>টাকা</div>
<div class="c">অবস্থা<b id="st">--</b></div>
<p>শেষ ১০ মিনিটের ক্ষমতা (mW)</p><canvas id="g" width="600" height="200"></canvas>
<p><button id="rl">লোড চালু/বন্ধ</button> <button id="rs">হিসাব শূন্য</button>
দাম <input id="p"> টাকা/kWh <button id="ps">রাখো</button></p>
<script>
const $ = i => document.getElementById(i);
const S = ['কিছু চলছে না', 'স্ট্যান্ডবাই', 'চলছে', 'বন্ধ করা', 'কেটে দিয়েছি!'];
const post = u => fetch(u, {method: 'POST'}).then(load);
async function load() {
  const d = await (await fetch('/api/data')).json();
  $('w').textContent = (d.mw / 1000).toFixed(2); $('ma').textContent = d.ma;
  $('v').textContent = d.v; $('wh').textContent = d.wh;
  $('sb').textContent = d.sb_pct;
  $('tk').textContent = d.month_tk ?? '--';
  $('st').textContent = S[d.state] + (d.left_on ? ' · ভুলে চালু?' : '');
  if (!$('p').value) $('p').value = d.tk_kwh;
  const h = await (await fetch('/api/history')).json();
  const c = $('g').getContext('2d'), top = Math.max(...h, 100);
  c.clearRect(0, 0, 600, 200); c.beginPath();
  h.forEach((y, i) => c.lineTo(i * 600 / 119, 195 - y * 190 / top));
  c.strokeStyle = '#0284c7'; c.lineWidth = 2; c.stroke();
}
$('rl').onclick = () => post('/api/relay');
$('rs').onclick = () => confirm('হিসাব শূন্য করবে?') && post('/api/reset');
$('ps').onclick = () => post('/api/tariff?tk=' + $('p').value);
load(); setInterval(load, 3000);
</script></body></html>)rawliteral";

void handleData() {
  float m = monthTk();
  int sbPct = energyWh > 0 ? lround(standbyWh * 100 / energyWh) : 0;
  String j = "{\"v\":" + String(busV, 2) + ",\"ma\":" + String(mA, 0)
           + ",\"mw\":" + String(mW, 0) + ",\"wh\":" + String(energyWh, 3)
           + ",\"sb_pct\":" + String(sbPct) + ",\"state\":" + String((int)state)
           + ",\"left_on\":" + (leftOn ? "true" : "false")
           + ",\"month_tk\":" + (isnan(m) ? String("null") : String(m, 1))
           + ",\"tk_kwh\":" + String(tkPerKwh, 2)
           + ",\"hours\":" + String(hoursCounted(), 2)
           + ",\"peak_ma\":" + String(peakMa, 0) + "}";
  server.send(200, "application/json", j);
}

void handleHistory() {                      // পুরোনো থেকে নতুন, mW
  String j = "[";
  for (int i = 0; i < histCount; i++) {
    if (i) j += ",";
    j += String(hist[(histHead - histCount + i + HIST_N) % HIST_N] * 10);
  }
  server.send(200, "application/json", j + "]");
}

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  if (WiFi.status() != WL_CONNECTED) {      // না পেলে নিজের নেটওয়ার্ক (অধ্যায় ৪৬)
    WiFi.mode(WIFI_AP);
    WiFi.softAP("P17-Energy", AP_PASS);
  }
  IPAddress ip = WiFi.getMode() == WIFI_AP ? WiFi.softAPIP() : WiFi.localIP();
  Serial.printf("ঠিকানা: http://energy.local · %s\n", ip.toString().c_str());
  MDNS.begin("energy");
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/data", HTTP_GET, handleData);
  server.on("/api/history", HTTP_GET, handleHistory);
  server.on("/api/relay", HTTP_POST, []() {  // কাটা অবস্থায় চাপ = আবার চালু
    if (state == P_TRIP) resetTrip(); else setRelay(!relayOn);
    server.send(200, "application/json", "{\"ok\":true}");
  });
  server.on("/api/reset", HTTP_POST, []() {
    resetCount(); server.send(200, "application/json", "{\"ok\":true}");
  });
  server.on("/api/tariff", HTTP_POST, []() {
    float t = server.arg("tk").toFloat();
    if (t < 1 || t > 50) {                  // অসম্ভব দাম নয়
      server.send(400, "application/json", "{\"ok\":false}");
      return;
    }
    tkPerKwh = t; prefs.putFloat("tk", t);
    server.send(200, "application/json", "{\"ok\":true}");
  });
  server.begin();
}
