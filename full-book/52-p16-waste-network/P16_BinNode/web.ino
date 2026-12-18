// P16 – web.ino: Wi-Fi (না পেলে নিজের নেটওয়ার্ক), binN.local, ছোট পাতা আর JSON

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>বিন-নোড</title>
<style>body{font-family:sans-serif;margin:12px;background:#f8fafc}
.c{display:inline-block;margin:4px;padding:8px 12px;border-radius:10px;
background:#fff;min-width:110px}b{font-size:1.6em;display:block}</style>
</head><body><h2 id="h">বিন</h2>
<div class="c">ভরা<b id="fill">--</b>%</div>
<div class="c">ভরার হার<b id="rate">--</b>% প্রতি ঘণ্টা</div>
<div class="c">ভরবে<b id="hrs">--</b>ঘণ্টা পরে</div>
<div class="c">গন্ধ Rs/R0<b id="odour">--</b>১ = পরিষ্কার</div>
<div class="c">তাপ<b id="t">--</b>°C</div>
<div class="c">ব্যবহার<b id="uses">--</b>বার</div>
<div class="c">জরুরি-মান<b id="score">--</b>অবস্থা: <span id="st"></span></div>
<p><button id="e">খালি করেছি</button> <small id="s"></small></p>
<script>
const $ = i => document.getElementById(i);
const S = ['ঠিক আছে', 'শিগগির', 'এখনই নাও', 'আগুন?', 'সেন্সর?'];
async function load() {
  try {
    const d = await (await fetch('/api/status')).json();
    $('h').textContent = 'বিন ' + d.id;
    for (const k of ['fill', 'rate', 'hrs', 'odour', 't', 'uses', 'score'])
      $(k).textContent = d[k] ?? '--';
    $('st').textContent = S[d.state];
    $('s').textContent = 'খালির পর ' + d.since_h + ' ঘণ্টা · ' + d.ip;
  } catch (e) { $('s').textContent = 'যোগাযোগ নেই…'; }
}
$('e').onclick = async () => {
  await fetch('/api/emptied', {method: 'POST'}); load();
};
load(); setInterval(load, 5000);
</script></body></html>)rawliteral";

String num(float v, int dec) { return isnan(v) ? "null" : String(v, dec); }

void handleStatus() {                       // সংগ্রাহক এই JSON পড়ে
  IPAddress ip = WiFi.getMode() == WIFI_AP ? WiFi.softAPIP() : WiFi.localIP();
  String j = "{\"id\":" + String(binId) + ",\"state\":" + String((int)state)
           + ",\"score\":" + String(score) + ",\"fill\":" + num(fillPct, 0)
           + ",\"rate\":" + num(rateH, 1)
           + ",\"hrs\":" + (hoursToFull < 0 ? String("null") : String(hoursToFull, 1))
           + ",\"odour\":" + num(ratio, 2) + ",\"t\":" + num(tempC, 0)
           + ",\"uses\":" + String(uses) + ",\"since_h\":" + String(sinceH(), 1)
           + ",\"ip\":\"" + ip.toString() + "\"}";
  server.send(200, "application/json", j);
}

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("Wi-Fi: %s\n", WiFi.localIP().toString().c_str());
  } else {                                  // মাঠে Wi-Fi নেই: ফোন থেকে সরাসরি দেখো
    WiFi.mode(WIFI_AP);
    String ap = "P16-Bin" + String(binId);
    WiFi.softAP(ap.c_str(), AP_PASS);
    Serial.printf("নিজের নেটওয়ার্ক %s · %s\n", ap.c_str(),
                  WiFi.softAPIP().toString().c_str());
  }
  MDNS.begin(("bin" + String(binId)).c_str());   // সংগ্রাহক খোঁজে bin1, bin2…
  MDNS.addService("http", "tcp", 80);
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/emptied", HTTP_POST, []() {
    markEmptied("ওয়েব");
    server.send(200, "application/json", "{\"ok\":true}");
  });
  server.begin();
}
