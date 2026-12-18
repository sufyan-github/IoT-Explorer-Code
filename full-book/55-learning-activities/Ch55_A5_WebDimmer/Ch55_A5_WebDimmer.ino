// অধ্যায় ৫৫ · অনুশীলন A5 – ফোন থেকে LED-এর উজ্জ্বলতা (০–১০০%)
// সংযোগ: সবুজ LED → ২২০ Ω → 26 · secrets.h-এ Wi-Fi
#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"
WebServer server(80);
const int LED = 26;
int level = 0;

const char PAGE[] PROGMEM = R"rawliteral(<!DOCTYPE html><html><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width"></head>
<body><h2>LED-এর উজ্জ্বলতা</h2><input id="s" type="range" min="0" max="100">
<b id="v"></b><script>
const s = document.getElementById('s'), v = document.getElementById('v');
s.oninput = () => { v.textContent = s.value + '%'; fetch('/set?l=' + s.value); };
</script></body></html>)rawliteral";

void setup() {
  Serial.begin(115200);
  ledcAttach(LED, 5000, 8);                  // ৫ kHz, ৮ বিট (অধ্যায় ৩০)
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/set", []() {
    level = constrain(server.arg("l").toInt(), 0, 100);
    ledcWrite(LED, level * 255 / 100);
    server.send(200, "text/plain", String(level));
  });
  server.begin();
  Serial.printf("http://%s\n", WiFi.localIP().toString().c_str());
}

void loop() { server.handleClient(); }
