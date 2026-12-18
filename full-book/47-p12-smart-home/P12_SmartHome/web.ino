// P12 – web.ino: ফোনের পাতা, অবস্থা JSON, মোড-যন্ত্র-দরজার আদেশ (POST)

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>আমার স্মার্ট বাড়ি</title>
<style>body{font-family:sans-serif;margin:12px;background:#f8fafc}
.c{background:#fff;border-radius:10px;padding:8px 12px;margin:8px 0}
button{margin:3px;padding:8px 12px;border:0;border-radius:8px;background:#e2e8f0}
button.on{background:#0d9488;color:#fff}b{font-size:1.3em}</style></head><body>
<h2>আমার স্মার্ট বাড়ি</h2><div class="c">মোড: <span id="mode"></span><br>
<button data-m="home">বাড়িতে</button><button data-m="night">রাত</button>
<button data-m="away">বাইরে</button> <b id="t">--</b> °C <b id="al"></b></div>
<div class="c">বাতি: <b id="light"></b> <span id="lightx"></span><br>
<button data-d="light" data-c="auto">নিজে</button><button data-d="light"
data-c="on">চালু</button><button data-d="light" data-c="off">বন্ধ</button></div>
<div class="c">পাখা: <b id="fan"></b> <span id="fanx"></span><br>
<button data-d="fan" data-c="auto">নিজে</button><button data-d="fan"
data-c="on">চালু</button><button data-d="fan" data-c="off">বন্ধ</button></div>
<div class="c">দরজা: <b id="door"></b><br><button data-s="open">খোলো</button>
<button data-s="close">বন্ধ করো</button></div>
<div class="c">শেষ ঘটনা:<ol id="ev"></ol></div>
<script>
const $ = i => document.getElementById(i);
const MODE = {home: 'বাড়িতে', night: 'রাত', away: 'বাইরে'};
const BN = {'light on': 'বাতি জ্বলল', 'light off': 'বাতি নিভল',
  'fan on': 'পাখা চলল', 'fan off': 'পাখা থামল', 'door open': 'দরজা খুলল',
  'door close': 'দরজা বন্ধ', 'mode home': 'মোড: বাড়িতে', 'mode night': 'মোড: রাত',
  'mode away': 'মোড: বাইরে', 'ALERT motion': 'সতর্কতা: নড়াচড়া!',
  'alert off': 'সতর্কতা বন্ধ', 'light auto': 'বাতি আবার নিজে',
  'fan auto': 'পাখা আবার নিজে'};
async function post(url) { await fetch(url, {method: 'POST'}); show(); }
document.querySelectorAll('button').forEach(b => b.onclick = () =>
  post(b.dataset.m ? '/api/mode?m=' + b.dataset.m :
       b.dataset.d ? '/api/dev?d=' + b.dataset.d + '&c=' + b.dataset.c :
       '/api/door?s=' + b.dataset.s));
async function show() {
  try {
    const s = await (await fetch('/api/state')).json();
    $('mode').textContent = MODE[s.mode]; $('t').textContent = s.temp ?? '--';
    $('al').textContent = s.alert ? '⚠ কেউ ঢুকেছে!' : '';
    for (const d of ['light', 'fan']) {
      $(d).textContent = s[d].on ? 'চালু' : 'বন্ধ';
      $(d + 'x').textContent = (s[d].cmd == 'auto' ? 'নিজে' : 'হাতে') +
        ' · মোট ' + s[d].min + ' মিনিট · ' + s[d].wh + ' Wh';
    }
    $('door').textContent = s.door ? 'খোলা' : 'বন্ধ';
    $('ev').innerHTML = s.events.map(e =>
      '<li>' + e.ago + ' s আগে: ' + (BN[e.w] || e.w) + '</li>').join('');
    document.querySelectorAll('[data-m]').forEach(b =>
      b.className = b.dataset.m == s.mode ? 'on' : '');
  } catch (e) { $('al').textContent = 'যোগাযোগ নেই…'; }
}
setInterval(show, 2000); show();
</script></body></html>
)rawliteral";

const char *MODE_NAME[] = {"home", "night", "away"};
const char *CMD_NAME[] = {"auto", "on", "off"};

void addDevice(String &s, Device &d, float watts) {
  unsigned long ms = onTime(d);
  s += "\"" + String(d.name) + "\":{\"on\":" + (d.on ? "true" : "false")
     + ",\"cmd\":\"" + CMD_NAME[d.cmd] + "\",\"min\":" + String(ms / 60000)
     + ",\"wh\":" + String(watts * ms / 3600000.0, 1) + "},";
}

void handleState() {
  unsigned long now = millis();
  String s = "{\"mode\":\"" + String(MODE_NAME[mode]) + "\",\"temp\":"
           + (isnan(tempC) ? String("null") : String(tempC, 0)) + ",";
  addDevice(s, light, LIGHT_W);
  addDevice(s, fan, FAN_W);
  s += "\"door\":" + String(doorOpen ? "true" : "false")
     + ",\"alert\":" + (now < alertUntil ? "true" : "false") + ",\"events\":[";
  for (int i = 0; i < min(evCount, 8); i++) {            // নতুন থেকে পুরোনো
    Event &e = events[(evCount - 1 - i) % 8];
    if (i) s += ',';
    s += "{\"ago\":" + String((now - e.t) / 1000) + ",\"w\":\"" + e.what + "\"}";
  }
  s += "]}";
  server.send(200, "application/json", s);
}

void ok() { server.send(200, "application/json", "{\"ok\":true}"); }
void bad() { server.send(400, "application/json", "{\"ok\":false}"); }

void handleMode() {
  String m = server.arg("m");
  for (int i = 0; i < 3; i++)
    if (m == MODE_NAME[i]) { setMode((Mode)i); return ok(); }
  bad();
}

void handleDev() {
  String d = server.arg("d"), c = server.arg("c");
  Device *dev = d == "light" ? &light : d == "fan" ? &fan : nullptr;
  for (int i = 0; i < 3 && dev; i++)
    if (c == CMD_NAME[i]) { command(*dev, (Cmd)i); return ok(); }
  bad();
}

void handleDoor() {
  String s = server.arg("s");
  if (s == "open" || s == "close") { setDoor(s == "open"); ok(); } else bad();
}

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("পাতা: http://%s  বা  http://p12.local\n",
                  WiFi.localIP().toString().c_str());
  } else {                                   // রাউটার নেই: নিজের নেটওয়ার্ক
    WiFi.mode(WIFI_AP);
    WiFi.softAP("P12-SmartHome", AP_PASS);
    Serial.printf("ফোনে P12-SmartHome-এ যুক্ত হয়ে http://%s\n",
                  WiFi.softAPIP().toString().c_str());
  }
  MDNS.begin("p12");
  server.on("/", []() {
    server.send_P(200, "text/html; charset=utf-8", PAGE);
  });
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/mode", HTTP_POST, handleMode);
  server.on("/api/dev", HTTP_POST, handleDev);
  server.on("/api/door", HTTP_POST, handleDoor);
  server.begin();
}

void netLoop() { server.handleClient(); }
