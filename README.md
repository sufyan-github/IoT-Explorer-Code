# IoT এক্সপ্লোরার: বইয়ের সব প্রোগ্রাম

"IoT এক্সপ্লোরার" বই দুটির (ESP32 শিক্ষা-কিট) সব Arduino প্রোগ্রাম, বইয়ের অধ্যায় ধরে সাজানো।
*All Arduino sketches of the Bangla books "IoT Explorer" (ESP32 kit), one folder per book chapter.*

| ফোল্ডার | বই | প্রোগ্রাম |
|---|---|---|
| [`full-book`](full-book/README.md) | **IoT এক্সপ্লোরার** · পূর্ণ বই (দুই খণ্ড, ৫৬ অধ্যায়): প্রতিটি প্রোগ্রামের পাশে বইয়ের পাতা-নম্বর | ১৪২টি |
| [`short-book`](short-book/README.md) | **IoT এক্সপ্লোরার · কিট নিয়ে শুরু** · ছোট বই | ২০টি |

## কীভাবে নামাবে

1. এই পাতার ওপরে সবুজ **Code** বোতাম → **Download ZIP**। (git জানলে: `git clone https://github.com/sufyan-github/IoT-Explorer-Code.git`)
2. ZIP খুলে নিজের বইয়ের ফোল্ডার, তারপর অধ্যায়ের ফোল্ডারে যাও, যেমন `full-book/49-p13-solar-monitor` বা `short-book/07-P5-smart-street-light`। বইয়ে প্রতিটি কোডের নিচে বা অধ্যায়ের QR কোডে এই ঠিকানাই দেওয়া।
3. প্রোগ্রামের ফোল্ডারের `.ino` ফাইলটি Arduino IDE-তে খোলো। ফোল্ডারের নাম আর `.ino`-র নাম একই থাকতে হবে; বাকি ট্যাব (`sensors.ino`, `oled_art.h` …) নিজেই খোলে। নাম বদলাবে না।
4. বোর্ড **ESP32 Dev Module**, core **esp32 by Espressif Systems 3.3.12**। তারপর Verify (✓), Upload (→)।

## লাইব্রেরি

Arduino IDE-র **Library Manager**-এ নাম খুঁজে, লেখক মিলিয়ে INSTALL; "Install all" এলে ওটাই চাপো। Wire, WiFi, Preferences, WebServer, HTTPClient core-এর সঙ্গেই আসে। দুই বইয়ের সব প্রোগ্রাম নিচের সংস্করণে আর ESP32 core 3.3.12-এ কম্পাইল করে দেখা।

| # | Library Manager-এ খোঁজো | লেখক | সংস্করণ |
|---|---|---|---|
| ১ | Adafruit SSD1306 | Adafruit | 2.5.18 |
| ২ | Adafruit GFX Library | Adafruit | 2.0.1 |
| ৩ | Adafruit BusIO | Adafruit | 1.17.4 |
| ৪ | DHT sensor library | Adafruit | 1.4.7 |
| ৫ | Adafruit Unified Sensor | Adafruit | 1.2.0 |
| ৬ | ESP32Servo | Kevin Harrington, John K. Bennett | 6.0.0 |

## secrets.h: নিজের তথ্য

১৯টি প্রোগ্রামে একটি `secrets.h` ট্যাব আছে (যেমন `Ch34_InternetClock`, `Ch34_WebDashboard`, `Ch34_WiFiConnect`, `Ch35_CloudTwoWay` …); তাতে এখন নমুনা লেখা (`YOUR_WIFI_NAME`, `XXXXXXXXXXXXXXXX`, `01XXXXXXXXX`)। আপলোডের আগে নিজের Wi-Fi-র নাম, পাসওয়ার্ড, ThingSpeak-এর key বা পরিবারের ফোন নম্বর বসাও। **নিজের তথ্য বসানো `secrets.h` কোথাও আপলোড বা শেয়ার কোরো না।**

## জেনে রাখো

- প্রোগ্রামের মন্তব্যে লেখা অধ্যায়-নম্বর পূর্ণ বই "IoT এক্সপ্লোরার"-এর (P19, P20 আর WiringCheck বাদে)। `short-book`-এর ফোল্ডার ছোট বইয়ের অধ্যায় ধরে।
- বইয়ে ছাপা কোড আর এখানকার কোড হুবহু এক। কোনো প্রোগ্রাম না চললে আগে তার জোড়া বইয়ের সার্কিট আর ধাপে ধাপে তালিকায় মিলিয়ে নাও।

## লাইসেন্স

এই রিপোর সব প্রোগ্রাম [MIT লাইসেন্সে](LICENSE): শেখা, বদলানো, নিজের বা স্কুলের প্রকল্পে ব্যবহার, অন্যকে দেওয়া, সবই করা যায়; শুধু স্বত্বের নোটিশটি (`Copyright (c) 2026 Md Abu Sufyan`) সঙ্গে রাখতে হবে। প্রোগ্রাম যেমন আছে তেমনই দেওয়া, কোনো নিশ্চয়তা ছাড়া। লাইসেন্সটি শুধু কোডের; বইয়ের লেখা আর ছবির সর্বস্বত্ব সংরক্ষিত।
*The code is MIT-licensed; the books' text and pictures are not covered.*

---
© ২০২৬ Md Abu Sufyan · কোড: MIT লাইসেন্স · প্রকাশক: TechNova Bangladesh ও EcoTech Youth Alliance (যৌথ প্রকাশনা)
