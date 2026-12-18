// P11 – web.ino: Wi-Fi (না পেলে নিজের নেটওয়ার্ক), ড্যাশবোর্ড, JSON, সেটিং, CSV

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>ঘরের প্রহরী</title>
<style>body{font-family:sans-serif;margin:12px;background:#f8fafc}
.c{display:inline-block;margin:4px;padding:8px 12px;border-radius:10px;
background:#fff;min-width:110px}b{font-size:1.6em;display:block}
canvas{width:100%;max-width:600px;background:#fff}input{width:60px}</style>
</head><body><h2>ঘরের আর্দ্রতা-তাপ প্রহরী</h2>
<div class="c">তাপমাত্রা<b id="t">--</b>°C</div>
<div class="c">আর্দ্রতা<b id="h">--</b>%</div>
<div class="c">অবস্থা<b id="lv">--</b></div>
<div class="c">৬৫%-এর ওপরে<b id="r">--</b>ঘণ্টা (২৪ ঘণ্টায়)</div>
<p>শেষ ২৪ ঘণ্টা: <span style="color:#0284c7">আর্দ্রতা (০–১০০%)</span> ·
<span style="color:#ea580c">তাপমাত্রা (০–৫০ °C)</span></p>
<canvas id="g" width="600" height="220"></canvas>
<form id="f">সতর্ক <input name="warnH">% · বিপদ <input name="alarmH">% ·
তাপ <input name="alarmT">°C <button>রাখো</button></form>
<p><a href="/history.csv">ইতিহাস নামাও (CSV)</a> · <small id="s"></small></p>
<script>
const $ = i => document.getElementById(i), f = $('f');
const L = ['ঠিক আছে', 'সতর্ক', 'বিপদ'];
async function data() {                  // প্রতি ৫ s: এখনকার মান
  try {
    const d = await (await fetch('/api/data')).json();
    $('t').textContent = d.t ?? '--'; $('h').textContent = d.h ?? '--';
    $('lv').textContent = L[d.level];
    $('r').textContent = (d.risk_min / 60).toFixed(1);
    $('s').textContent = 'চালু ' + d.uptime_min + ' মিনিট · ' + d.ip;
    if (!f.dataset.done) {               // ফর্মে একবারই বর্তমান সেটিং
      for (const k of ['warnH', 'alarmH', 'alarmT']) f[k].value = d[k];
      f.dataset.done = 1;
    }
  } catch (e) { $('s').textContent = 'যোগাযোগ নেই…'; }
}
async function chart() {                 // প্রতি মিনিটে: ২৪ ঘণ্টার রেখা
  const d = await (await fetch('/api/history')).json();
  const c = $('g').getContext('2d'), n = d.h.length;
  const X = i => 600 - (n - 1 - i) * 600 / 287, Y = p => 220 - p * 2.2;
  c.clearRect(0, 0, 600, 220);
  c.fillStyle = '#fee2e2'; c.fillRect(0, 0, 600, Y(d.alarmH));
  c.fillStyle = '#fef9c3';
  c.fillRect(0, Y(d.alarmH), 600, Y(d.warnH) - Y(d.alarmH));
  for (const [a, col, k] of [[d.h, '#0284c7', 1], [d.t, '#ea580c', 2]]) {
    c.beginPath();
    a.forEach((v, i) => { const y = Y(v / 10 * k);
      i ? c.lineTo(X(i), y) : c.moveTo(X(i), y); });
    c.strokeStyle = col; c.lineWidth = 2; c.stroke();
  }
}
f.onsubmit = async e => {                // সেটিং পাঠানো (POST)
  e.preventDefault();
  const r = await fetch('/api/settings',
    {method: 'POST', body: new URLSearchParams(new FormData(f))});
  $('s').textContent = (await r.json()).msg; chart();
};
setInterval(data, 5000); setInterval(chart, 60000); data(); chart();
</script></body></html>
)rawliteral";

void num(char *out, size_t n, float v, int dec) {   // NaN → null (অধ্যায় ৩৫)
  if (isnan(v)) snprintf(out, n, "null"); else snprintf(out, n, "%.*f", dec, v);
}

void handleData() {
  char t[10], h[10], json[260];
  num(t, sizeof(t), tempC, 1); num(h, sizeof(h), hum, 0);
  IPAddress ip = WiFi.getMode() == WIFI_AP ? WiFi.softAPIP() : WiFi.localIP();
  snprintf(json, sizeof(json),
    "{\"t\":%s,\"h\":%s,\"level\":%d,\"risk_min\":%d,\"warnH\":%.0f,\"alarmH\":%.0f,"
    "\"alarmT\":%.0f,\"uptime_min\":%lu,\"dht_errors\":%d,\"ip\":\"%s\"}",
    t, h, level, riskMinutes(), warnH, alarmH, alarmT, millis() / 60000, dhtErrors,
    ip.toString().c_str());
  server.send(200, "application/json", json);
}

void handleHistory() {                         // পুরোনো থেকে নতুন, ×১০ পূর্ণসংখ্যা
  String s; s.reserve(4200);
  s = "{\"step_min\":5,\"warnH\":" + String(warnH, 0)
    + ",\"alarmH\":" + String(alarmH, 0);
  for (int k = 0; k < 2; k++) {
    s += k ? "],\"t\":[" : ",\"h\":[";
    for (int i = 0; i < histCount; i++) {
      if (i) s += ',';
      s += k ? histT[histIndex(i)] : histH[histIndex(i)];
    }
  }
  s += "]}";
  server.send(200, "application/json", s);
}

void handleCsv() {                             // স্প্রেডশিটে খোলার জন্য
  String s = "minutes_ago,temp_c,rh_pct\n";
  for (int i = 0; i < histCount; i++) {
    int j = histIndex(i);
    s += String((histCount - 1 - i) * 5) + ',' + String(histT[j] / 10.0, 1) + ','
       + String(histH[j] / 10.0, 1) + '\n';
  }
  server.send(200, "text/csv", s);
}

void handleSettings() {                        // যাচাই করে তবেই রাখা
  float w = server.arg("warnH").toFloat(), a = server.arg("alarmH").toFloat();
  float t = server.arg("alarmT").toFloat();
  if (w < 30 || a > 95 || w + HYST >= a || t < 20 || t > 50) {
    server.send(400, "application/json",
                "{\"msg\":\"ভুল মান: ৩০ ≤ সতর্ক < বিপদ ≤ ৯৫, তাপ ২০–৫০\"}");
    return;
  }
  warnH = w; alarmH = a; alarmT = t;
  prefs.putFloat("warnH", w); prefs.putFloat("alarmH", a);
  prefs.putFloat("alarmT", t);
  server.send(200, "application/json", "{\"msg\":\"রাখা হলো\"}");
}

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("ড্যাশবোর্ড: http://%s  বা  http://p11.local\n",
                  WiFi.localIP().toString().c_str());
  } else {                          // রাউটার নেই: নিজের নেটওয়ার্ক (অধ্যায় ৩৪)
    WiFi.mode(WIFI_AP);
    WiFi.softAP("P11-RoomWatch", AP_PASS);
    Serial.printf("Wi-Fi পাইনি। ফোনে P11-RoomWatch-এ যুক্ত হয়ে http://%s\n",
                  WiFi.softAPIP().toString().c_str());
  }
  MDNS.begin("p11");
  server.on("/", []() {
    server.send_P(200, "text/html; charset=utf-8", PAGE);
  });
  server.on("/api/data", HTTP_GET, handleData);
  server.on("/api/history", HTTP_GET, handleHistory);
  server.on("/api/settings", HTTP_POST, handleSettings);
  server.on("/history.csv", HTTP_GET, handleCsv);
  server.begin();
}

void netLoop() { server.handleClient(); }
