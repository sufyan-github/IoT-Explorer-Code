// P16 – route.ino: জরুরি-মান অনুযায়ী সাজানো, আর নিকটতম-প্রতিবেশী পথ

float dist(float x1, float y1, float x2, float y2) { return hypot(x2 - x1, y2 - y1); }

void rankBins() {                           // বড় জরুরি-মান আগে; বন্ধ বিন শেষে
  for (int k = 0; k < N_BINS; k++) order[k] = k;
  for (int i = 1; i < N_BINS; i++)
    for (int j = i; j > 0; j--) {
      BinData &a = data[order[j]], &b = data[order[j - 1]];
      int sa = a.online ? a.score : -1, sb = b.online ? b.score : -1;
      if (sa <= sb) break;
      int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t;
    }
}

float tourLength(const int *list, int n) {  // ডিপো → তালিকার ক্রমে → ডিপো
  float x = 0, y = 0, m = 0;
  for (int i = 0; i < n; i++) {
    m += dist(x, y, BINS[list[i]].x, BINS[list[i]].y);
    x = BINS[list[i]].x; y = BINS[list[i]].y;
  }
  return m + dist(x, y, 0, 0);
}

void planRoute() {                          // প্রতিবার সবচেয়ে কাছের বাকি বিনে যাও
  bool need[N_BINS]; int left = 0;
  for (int k = 0; k < N_BINS; k++) {   // আজ যেতে হবে: মান ≥ PICK, বা সাড়া নেই
    need[k] = !data[k].online || data[k].score >= PICK;
    if (need[k]) left++;
  }
  routeLen = 0;
  float x = 0, y = 0;
  while (left > 0) {
    int best = -1; float bestD = 1e9;
    for (int k = 0; k < N_BINS; k++)
      if (need[k] && dist(x, y, BINS[k].x, BINS[k].y) < bestD) {
        bestD = dist(x, y, BINS[k].x, BINS[k].y); best = k;
      }
    route[routeLen++] = best; need[best] = false; left--;
    x = BINS[best].x; y = BINS[best].y;
  }
  routeM = tourLength(route, routeLen);
  int all[N_BINS];
  for (int k = 0; k < N_BINS; k++) all[k] = k;
  allM = tourLength(all, N_BINS);           // পুরোনো নিয়ম: রোজ সব বিন, একই ক্রমে
}

void drawList() {                           // OLED: জরুরি-ক্রমে চার সারি, নিচে পথ
  const char *st[] = {"ok", "SOON", "NOW", "FIRE", "CHECK"};
  oled.clearDisplay(); oled.setTextSize(1);
  for (int i = 0; i < N_BINS && i < 4; i++) {
    BinData &d = data[order[i]];
    const char *nm = BINS[order[i]].name;
    oled.setCursor(0, i * 11);
    if (!d.online) oled.printf("%-5s  off", nm);
    else if (d.fill < 0) oled.printf("%-5s  --%% %s", nm, st[d.state]);
    else oled.printf("%-5s %3d%% %s", nm, d.fill, st[d.state]);
  }
  oled.setCursor(0, 50);
  oled.printf("route %d bins %.0fm", routeLen, routeM);
  oled.display();
}
