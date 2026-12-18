// অধ্যায় ৫৫ · অনুশীলন A3 – নিজের JSON ঠিকানা: http://ex-a3.local/api
// সংযোগ: DHT11 → 4 · LDR AO → 34 · secrets.h-এ Wi-Fi
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DHT.h>
#include "secrets.h"
WebServer server(80);
DHT dht(4, DHT11);

String num(float v) { return isnan(v) ? "null" : String(v, 1); }   // NaN নয়, null

void handleApi() {
  String j = "{\"t\":" + num(dht.readTemperature()) + ",\"h\":"
           + num(dht.readHumidity()) + ",\"light\":" + String(analogRead(34))
           + ",\"uptime_s\":" + String(millis() / 1000) + "}";
  server.send(200, "application/json", j);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  MDNS.begin("ex-a3");
  server.on("/api", handleApi);
  server.onNotFound([]() { server.send(404, "text/plain", "শুধু /api আছে"); });
  server.begin();
  Serial.printf("http://%s/api\n", WiFi.localIP().toString().c_str());
}

void loop() { server.handleClient(); }
