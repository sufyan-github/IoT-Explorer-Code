// P16 – web.ino: সংগ্রাহকের পাতা — জরুরি-ক্রমে তালিকা আর আজকের পথ

String binsJson() {
  String j = "{\"bins\":[";
  for (int i = 0; i < N_BINS; i++) {
    BinData &d = data[order[i]];
    if (i) j += ",";
    j += "{\"name\":\"" + String(BINS[order[i]].name) + "\",\"online\":"
       + (d.online ? "true" : "false") + ",\"score\":" + String(d.score)
       + ",\"state\":" + String(d.state) + ",\"fill\":" + String(d.fill)
       + ",\"hrs\":" + (isnan(d.hrs) ? String("null") : String(d.hrs, 1)) + "}";
  }
  j += "],\"route\":[";
  for (int i = 0; i < routeLen; i++)
    j += String(i ? ",\"" : "\"") + BINS[route[i]].name + "\"";
  j += "],\"route_m\":" + String(routeM, 0) + ",\"all_m\":" + String(allM, 0) + "}";
  return j;
}

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width"><title>বিন-সংগ্রাহক</title>
<style>body{font-family:sans-serif;margin:12px;background:#f8fafc}
td,th{padding:4px 10px;border-bottom:1px solid #ddd}.n{color:#dc2626}</style>
</head><body><h2>আজ কোন বিন আগে</h2>
<table id="t"></table><h3>আজকের পথ</h3><p id="r"></p>
<script>
const S = ['ঠিক আছে', 'শিগগির', 'এখনই নাও', 'আগুন?', 'সেন্সর?'];
async function load() {
  const d = await (await fetch('/api/bins')).json();
  let h = '<tr><th>বিন</th><th>ভরা %</th><th>ভরবে (ঘণ্টা)</th>' +
    '<th>মান</th><th>অবস্থা</th></tr>';
  for (const b of d.bins)
    h += b.online ? `<tr><td>${b.name}</td><td>${b.fill}</td>` +
      `<td>${b.hrs ?? '--'}</td><td>${b.score}</td>` +
      `<td class="${b.state >= 2 ? 'n' : ''}">${S[b.state]}</td></tr>`
      : `<tr><td>${b.name}</td><td colspan="4">সাড়া নেই: গিয়ে দেখো</td></tr>`;
  document.getElementById('t').innerHTML = h;
  document.getElementById('r').textContent = d.route.length
    ? 'ডিপো → ' + d.route.join(' → ') + ' → ডিপো · ' + d.route_m +
      ' মিটার (সব বিনে গেলে ' + d.all_m + ' মিটার)' : 'আজ কোনো বিনে যেতে হবে না';
}
load(); setInterval(load, 10000);
</script></body></html>)rawliteral";

void webBegin() {
  server.on("/", []() { server.send_P(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/bins", HTTP_GET, []() {
    server.send(200, "application/json", binsJson());
  });
  server.begin();
}
