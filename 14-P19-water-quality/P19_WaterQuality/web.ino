// P19 – web.ino: Wi-Fi (অপেক্ষাহীন), ফোনের ওয়েবপাতা আর JSON

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8"><title>পানির মান</title>
<meta name="viewport" content="width=device-width">
<style>body{font-family:sans-serif;text-align:center;background:#ecfeff}
.c{display:inline-block;margin:6px;padding:10px 16px;border-radius:10px;
background:#fff;min-width:120px} b{font-size:1.8em;display:block}</style>
</head><body><h2>পানির মান</h2><h3 id="g">--</h3>
<div class="c">pH<b id="p">--</b></div><div class="c">TDS<b id="d">--</b>ppm</div>
<div class="c">ঘোলাভাব<b id="u">--</b>%</div>
<div class="c">পানির তাপ<b id="w">--</b>°C</div>
<div class="c">বাতাস<b id="a">--</b>°C</div><div class="c">আর্দ্রতা<b id="h">--</b>%</div>
<script>
const G=['নিরাপদ সীমায়','সাবধান','অনিরাপদ','মাপছি…'];
async function u(){try{const d=await (await fetch('/api/data')).json();
for(const k of 'pduwah')document.getElementById(k).textContent=d[k]??'--';
document.getElementById('g').textContent=G[d.g];}catch(e){}}
setInterval(u,5000);u();
</script></body></html>
)rawliteral";

void num(char *out, size_t n, float v, int dec) {            // NAN → null
  if (isnan(v)) snprintf(out, n, "null"); else snprintf(out, n, "%.*f", dec, v);
}

void handleData() {
  char p[10], d[10], u[10], w[10], a[10], h[10], json[200];
  num(p, 10, phVal, 2); num(d, 10, tdsPpm, 0); num(u, 10, turbPct, 1);
  num(w, 10, waterC, 1); num(a, 10, airC, 1); num(h, 10, airHum, 0);
  snprintf(json, sizeof(json),
           "{\"p\":%s,\"d\":%s,\"u\":%s,\"w\":%s,\"a\":%s,\"h\":%s,\"g\":%d}",
           p, d, u, w, a, h, overall);
  server.send(200, "application/json", json);
}

void netBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);                 // অপেক্ষা নেই: Wi-Fi ছাড়াও মাপ চলে
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/data", HTTP_GET, handleData);
  server.begin();
}

void netLoop() {
  static bool announced = false;
  if (WiFi.status() == WL_CONNECTED && !announced) {
    announced = true;
    MDNS.begin("water");
    Serial.print("ওয়েবপাতা: http://water.local বা http://");
    Serial.println(WiFi.localIP());
  }
  server.handleClient();
}
