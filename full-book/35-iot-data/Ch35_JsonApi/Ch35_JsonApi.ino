// অধ্যায় ৩৫ – তথ্য JSON-এ, পাতা আলাদা: /api/data থেকে মান, পাতা নিজে আঁকে চলমান রেখাচিত্র
// সংযোগ: DHT11 → GPIO 4 · LDR AO → GPIO 34 · লাল LED GPIO 25 (২২০ Ω) · Serial: 115200
// secrets.h-এ Wi-Fi-এর নাম-পাসওয়ার্ড (অধ্যায় ৩৪)
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>
#include "secrets.h"
const int LDR_PIN = 34, LED_PIN = 25;
WebServer server(80);
DHT dht(4, DHT11);
float tempC = NAN, hum = NAN;
bool ledOn = false;

// একবারই পাঠানো পাতা: HTML + JavaScript; মান আনে fetch() দিয়ে, প্রতি ২ সেকেন্ডে
const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>IoT ল্যাব API</title>
<style>body{font-family:sans-serif;text-align:center}b{font-size:1.8em}
button{margin:6px;padding:10px 20px;border:0;border-radius:8px;
background:#0d9488;color:#fff}</style></head><body><h2>আমার ESP32 (JSON)</h2>
<p>তাপমাত্রা <b id="t">--</b> °C · আর্দ্রতা <b id="h">--</b> % · আলো <b id="l">--</b> %</p>
<canvas id="c" width="300" height="120" style="border:1px solid #ccc"></canvas>
<p>LED: <span id="led">?</span><br><button onclick="led('on')">জ্বালাও</button>
<button onclick="led('off')">নেভাও</button></p><p><small id="s"></small></p>
<script>
const pts = [];
function draw() {
  const c = document.getElementById('c').getContext('2d');
  c.clearRect(0, 0, 300, 120); c.beginPath();
  pts.forEach((v, i) => { const x = i * 10, y = 110 - (v - 20) * 5;
    i ? c.lineTo(x, y) : c.moveTo(x, y); });
  c.strokeStyle = '#0d9488'; c.lineWidth = 2; c.stroke();
}
async function update() {
  try {
    const r = await fetch('/api/data');
    const d = await r.json();
    document.getElementById('t').textContent = d.temp ?? '--';
    document.getElementById('h').textContent = d.hum ?? '--';
    document.getElementById('l').textContent = d.light;
    document.getElementById('led').textContent = d.led ? 'জ্বলছে' : 'নেভানো';
    document.getElementById('s').textContent =
      'চালু ' + d.uptime_s + ' s · সংকেত ' + d.rssi + ' dBm';
    if (d.temp !== null) { pts.push(d.temp); if (pts.length > 30) pts.shift(); draw(); }
  } catch (e) { document.getElementById('s').textContent = 'যোগাযোগ নেই…'; }
}
async function led(state) {
  await fetch('/api/led?state=' + state, {method: 'POST'}); update(); }
setInterval(update, 2000); update();
</script></body></html>
)rawliteral";

void handleData() {                              // শুধু তথ্য, JSON-এ
  char t[12], h[12];                             // JSON-এ NaN চলে না, তাই "null"
  if (isnan(tempC)) strcpy(t, "null"); else snprintf(t, sizeof(t), "%.1f", tempC);
  if (isnan(hum))   strcpy(h, "null"); else snprintf(h, sizeof(h), "%.0f", hum);
  int light = 100 - analogRead(LDR_PIN) * 100 / 4095;
  char json[200];
  snprintf(json, sizeof(json),
           "{\"temp\":%s,\"hum\":%s,\"light\":%d,"
           "\"led\":%s,\"uptime_s\":%lu,\"rssi\":%d}",
           t, h, light, ledOn ? "true" : "false", millis() / 1000, WiFi.RSSI());
  server.send(200, "application/json", json);
}

void handleLed() {                               // অবস্থা বদলায়: তাই POST
  String s = server.arg("state");
  if (s == "on" || s == "off") {
    ledOn = (s == "on");
    digitalWrite(LED_PIN, ledOn);
    server.send(200, "application/json", ledOn ? "{\"led\":true}" : "{\"led\":false}");
  } else {
    server.send(400, "application/json", "{\"error\":\"state must be on or off\"}");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(250);
  Serial.printf("\nপাতা: http://%s  ·  তথ্য: http://%s/api/data\n",
                WiFi.localIP().toString().c_str(), WiFi.localIP().toString().c_str());
  MDNS.begin("iotlab");
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/data", HTTP_GET, handleData);
  server.on("/api/led", HTTP_POST, handleLed);
  server.begin();
}

void loop() {
  server.handleClient();
  static unsigned long tDht = 0;
  if (millis() - tDht >= 2000) {
    tDht = millis();
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { tempC = t; hum = h; }
  }
}
