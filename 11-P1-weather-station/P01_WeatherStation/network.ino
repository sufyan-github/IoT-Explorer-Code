// P1 – network.ino: Wi-Fi (অপেক্ষাহীন), NTP সময়, ওয়েবপাতা ও JSON API, ThingSpeak

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8"><title>আবহাওয়া কেন্দ্র</title>
<meta name="viewport" content="width=device-width">
<style>body{font-family:sans-serif;text-align:center;background:#f0fdf4}
.c{display:inline-block;margin:6px;padding:10px 16px;border-radius:10px;
background:#fff;min-width:120px} b{font-size:1.8em;display:block}</style>
</head><body><h2>আমার আবহাওয়া কেন্দ্র</h2>
<div class="c">তাপমাত্রা<b id="t">--</b>°C</div><div class="c">অনুভূত<b id="f">--</b>°C</div>
<div class="c">আর্দ্রতা<b id="h">--</b>%</div><div class="c">শিশিরাঙ্ক<b id="d">--</b>°C</div>
<div class="c">আলো<b id="l">--</b>%</div><div class="c">বৃষ্টি<b id="r">--</b>%</div>
<p id="s"></p>
<script>
async function u(){try{const d=await (await fetch('/api/data')).json();
for(const k of 'tfhdlr')document.getElementById(k).textContent=d[k]??'--';
document.getElementById('s').textContent=d.time+' · '+d.level;}catch(e){}}
setInterval(u,3000);u();
</script></body></html>
)rawliteral";

void num(char *out, size_t n, float v, int dec) {          // NaN → null (অধ্যায় ৩৫)
  if (isnan(v)) snprintf(out, n, "null"); else snprintf(out, n, "%.*f", dec, v);
}

void handleData() {
  char t[10], f[10], h[10], d[10], tm_[24] = "unknown", json[220];
  num(t, 10, tempC, 1); num(f, 10, feelsC, 1); num(h, 10, hum, 0); num(d, 10, dewC, 1);
  struct tm now;
  if (getLocalTime(&now, 0)) strftime(tm_, sizeof(tm_), "%Y-%m-%d %H:%M", &now);
  snprintf(json, sizeof(json),
           "{\"t\":%s,\"f\":%s,\"h\":%s,\"d\":%s,\"l\":%.0f,\"r\":%d,"
           "\"level\":\"%s\",\"time\":\"%s\",\"dht_errors\":%d}",
           t, f, h, d, lightPct, rainPct, heatLevel(feelsC), tm_, dhtErrors);
  server.send(200, "application/json", json);
}

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);                        // অপেক্ষা নেই
  configTzTime("BDT-6", "bd.pool.ntp.org", "pool.ntp.org");   // অধ্যায় ৩৪
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/data", HTTP_GET, handleData);
  server.begin();
}

void netLoop() {
  static bool announced = false;
  if (WiFi.status() == WL_CONNECTED && !announced) {      // প্রথমবার যুক্ত হলে একবার জানাও
    announced = true;
    MDNS.begin("weather");
    Serial.printf("ওয়েবপাতা: http://%s  (বা http://weather.local)\n",
                  WiFi.localIP().toString().c_str());
  }
  server.handleClient();
}

void cloudSend() {                                         // ThingSpeak, HTTPS (অধ্যায় ৩৫)
  if (WiFi.status() != WL_CONNECTED || isnan(tempC)) return;
  WiFiClientSecure tls;
  tls.setInsecure();
  HTTPClient http;
  http.setTimeout(8000);
  String url = "https://api.thingspeak.com/update?api_key=" + String(TS_WRITE_KEY) +
               "&field1=" + String(tempC, 1) + "&field2=" + String(hum, 0) +
               "&field3=" + String(lightPct, 0) + "&field4=" + String(rainPct) +
               "&field5=" + String(feelsC, 1) + "&field6=" + String(dewC, 1);
  if (http.begin(tls, url)) {
    int code = http.GET();
    String body = http.getString();
    Serial.printf("ক্লাউড: HTTP %d, এন্ট্রি %s\n", code, body.c_str());
    http.end();
  }
}
