# IoT এক্সপ্লোরার · কিট নিয়ে শুরু: বইয়ের সব প্রোগ্রাম

"IoT এক্সপ্লোরার — কিট নিয়ে শুরু" বইয়ের (ESP32 শিক্ষা-কিট) সব ২০টি প্রোগ্রাম, বইয়ের অধ্যায় ধরে সাজানো।
*All 20 Arduino sketches of the Bangla book "IoT Explorer — Getting started with the kit" (ESP32), one folder per chapter.*

## কীভাবে নামাবে

1. এই পাতার ওপরে সবুজ **Code** বোতাম → **Download ZIP**। (git জানলে: `git clone https://github.com/sufyan-github/IoT-Explorer-Code.git`)
2. ZIP খুলে অধ্যায়ের ফোল্ডারে যাও, যেমন `07-P5-smart-street-light`।
3. প্রোগ্রামের ফোল্ডারের `.ino` ফাইলটি Arduino IDE-তে খোলো। ফোল্ডারের নাম আর `.ino`-র নাম একই থাকতে হবে; বাকি ট্যাব (`sensors.ino`, `oled_art.h` …) নিজেই খোলে। নাম বদলাবে না।
4. বোর্ড **ESP32 Dev Module**, core **esp32 by Espressif Systems 3.3.12** (বইয়ের অধ্যায় ৬.৩–৬.৪)। তারপর Verify (✓), Upload (→)।

## অধ্যায় অনুযায়ী প্রোগ্রাম

| অধ্যায় | বিষয় | প্রোগ্রাম | লাইব্রেরি |
|---|---|---|---|
| ৪ | ESP32, ব্রেডবোর্ড আর প্রথম LED | [`Ch09_FirstBreadboard`](04-esp32-breadboard/Ch09_FirstBreadboard/Ch09_FirstBreadboard.ino): ব্রেডবোর্ডের LED জ্বালানো-নেভানো | — |
|  |  | [`Ch13_TrafficLight`](04-esp32-breadboard/Ch13_TrafficLight/Ch13_TrafficLight.ino): তিন LED-এর ট্রাফিক বাতি | — |
| ৫ | কোড ছাড়া দুই প্রকল্প | কোড নেই, শুধু তার জোড়া | — |
| ৬ | Arduino IDE আর প্রথম প্রোগ্রাম | [`Ch31_FirstBlink`](06-arduino-ide/Ch31_FirstBlink/Ch31_FirstBlink.ino): প্রথম আপলোড: বোর্ডের নীল LED মিটমিট, Serial-এ গণনা | — |
|  |  | [`WiringCheck`](06-arduino-ide/WiringCheck/WiringCheck.ino): প্রতিটি প্রকল্পের তার ধাপে ধাপে পরীক্ষার প্রোগ্রাম (Serial-এ আদেশ) | — |
|  |  | [`Ch32_LightLevels`](06-arduino-ide/Ch32_LightLevels/Ch32_LightLevels.ino): আলোর মাপে তিন LED: if, else if, switch আর && | — |
| ৭ | প্রকল্প P5 · স্মার্ট সড়কবাতি | [`P05_LampTest`](07-P5-smart-street-light/P05_LampTest/P05_LampTest.ino): অংশ-পরীক্ষা: তিন উজ্জ্বলতা, LDR আর PIR | — |
|  |  | [`P05_SmartStreet`](07-P5-smart-street-light/P05_SmartStreet/P05_SmartStreet.ino): স্মার্ট সড়কবাতি | — |
| ৮ | প্রকল্প P7 · বৃষ্টি-প্রহরী | [`P07_RainTest`](08-P7-rain-guard/P07_RainTest/P07_RainTest.ino): অংশ-পরীক্ষা: বৃষ্টি-বোর্ডের মান, ঢাকনার দুই কোণ | ৬ |
|  |  | [`P07_RainGuard`](08-P7-rain-guard/P07_RainGuard/P07_RainGuard.ino): বৃষ্টি-প্রহরী | ৬ |
| ৯ | প্রকল্প P4 · স্মার্ট ডাস্টবিন | [`P04_PartsCheck`](09-P4-smart-dustbin/P04_PartsCheck/P04_PartsCheck.ino): অংশ-পরীক্ষা: দূরত্ব, IR, সার্ভোর কোণ | ৬ |
|  |  | [`P04_SmartBin`](09-P4-smart-dustbin/P04_SmartBin/P04_SmartBin.ino): স্মার্ট ডাস্টবিন | ৬ |
| ১০ | প্রকল্প P8 · গতি-শনাক্ত নিরাপত্তা ব্যবস্থা | [`P08_Guard`](10-P8-security/P08_Guard/P08_Guard.ino): গতি-শনাক্ত নিরাপত্তা ব্যবস্থা (ট্যাব: input, display) | ১, ২, ৩ |
| ১১ | প্রকল্প P1 · স্মার্ট আবহাওয়া কেন্দ্র | [`P01_WeatherStation`](11-P1-weather-station/P01_WeatherStation/P01_WeatherStation.ino): স্মার্ট আবহাওয়া কেন্দ্র (ট্যাব: sensors, network, display) | ১, ২, ৩, ৪, ৫ |
| ১২ | প্রকল্প P2 · স্মার্ট কৃষি ও গাছের পর্যবেক্ষক | [`P02_SoilCalibrate`](12-P2-plant-monitor/P02_SoilCalibrate/P02_SoilCalibrate.ino): মাটির সেন্সরের ক্যালিব্রেশন: শুকনো আর ভেজা মান রাখা | ১, ২, ৩ |
|  |  | [`P02_PlantMonitor`](12-P2-plant-monitor/P02_PlantMonitor/P02_PlantMonitor.ino): স্মার্ট কৃষি ও গাছের যত্ন (ট্যাব: sensors, status, display) | ১, ২, ৩, ৪, ৫ |
| ১৩ | প্রকল্প P9 · স্মার্ট পার্কিং ব্যবস্থা | [`P09_GateTest`](13-P9-smart-parking/P09_GateTest/P09_GateTest.ino): অংশ-পরীক্ষা: IR, HC-SR04, গেটের কোণ, RGB | ৬ |
|  |  | [`P09_Parking`](13-P9-smart-parking/P09_Parking/P09_Parking.ino): স্মার্ট পার্কিং ব্যবস্থা (ট্যাব: sensors, display) | ১, ২, ৩, ৬ |
| ১৪ | প্রকল্প P19 · পানির মান পর্যবেক্ষণ ব্যবস্থা | [`P19_WaterQuality`](14-P19-water-quality/P19_WaterQuality/P19_WaterQuality.ino): পানির মান পর্যবেক্ষণ (ট্যাব: probes, web, display) | ১, ২, ৩, ৪, ৫ |
| ১৫ | প্রকল্প P20 · বেসিক ফোনে স্মার্ট হোম ও বিদ্যুৎ সাশ্রয় | [`P20_SmsTest`](15-P20-smart-home-sms/P20_SmsTest/P20_SmsTest.ino): কম্পিউটার আর SIM800L-এর মাঝে সেতু: AT আদেশ পরীক্ষা | — |
|  |  | [`P20_SmartHomeSMS`](15-P20-smart-home-sms/P20_SmartHomeSMS/P20_SmartHomeSMS.ino): বেসিক ফোনে স্মার্ট হোম (ট্যাব: sms, energy, display) | ১, ২, ৩ |

## লাইব্রেরি

Arduino IDE-র **Library Manager**-এ নাম খুঁজে, লেখক মিলিয়ে INSTALL; "Install all" এলে ওটাই চাপো (বইয়ের অধ্যায় ৬.৫)। Wire, WiFi, Preferences, WebServer core-এর সঙ্গেই আসে। সব প্রোগ্রাম নিচের সংস্করণে কম্পাইল করে দেখা।

| # | Library Manager-এ খোঁজো | লেখক | সংস্করণ |
|---|---|---|---|
| ১ | Adafruit SSD1306 | Adafruit | 2.5.18 |
| ২ | Adafruit GFX Library | Adafruit | 2.0.1 |
| ৩ | Adafruit BusIO | Adafruit | 1.17.4 |
| ৪ | DHT sensor library | Adafruit | 1.4.7 |
| ৫ | Adafruit Unified Sensor | Adafruit | 1.2.0 |
| ৬ | ESP32Servo | Kevin Harrington, John K. Bennett | 6.0.0 |

## secrets.h: নিজের তথ্য

`P01_WeatherStation`, `P19_WaterQuality` আর `P20_SmartHomeSMS`-এ একটি `secrets.h` ট্যাব আছে; তাতে এখন নমুনা লেখা (`YOUR_WIFI_NAME`, `01XXXXXXXXX`)। আপলোডের আগে নিজের Wi-Fi-র নাম, পাসওয়ার্ড বা পরিবারের ফোন নম্বর বসাও। **নিজের তথ্য বসানো `secrets.h` কোথাও আপলোড বা শেয়ার কোরো না।**

## জেনে রাখো

- প্রোগ্রামের মন্তব্যে লেখা অধ্যায়-নম্বর পূর্ণ বই "IoT এক্সপ্লোরার"-এর (P19, P20 আর WiringCheck বাদে)। এই রিপোর ফোল্ডার ছোট বইয়ের অধ্যায় ধরে।
- বইয়ে ছাপা কোড আর এখানকার কোড হুবহু এক। কোনো প্রোগ্রাম না চললে আগে তার জোড়া বইয়ের ধাপে ধাপে তালিকায় আর `WiringCheck` দিয়ে মিলিয়ে নাও।

## লাইসেন্স

এই রিপোর সব প্রোগ্রাম [MIT লাইসেন্সে](LICENSE): শেখা, বদলানো, নিজের বা স্কুলের প্রকল্পে ব্যবহার, অন্যকে দেওয়া, সবই করা যায়; শুধু স্বত্বের নোটিশটি (`Copyright (c) 2026 Md Abu Sufyan`) সঙ্গে রাখতে হবে। প্রোগ্রাম যেমন আছে তেমনই দেওয়া, কোনো নিশ্চয়তা ছাড়া। লাইসেন্সটি শুধু কোডের; বইয়ের লেখা আর ছবির সর্বস্বত্ব সংরক্ষিত।
*The code is MIT-licensed; the book's text and pictures are not covered.*

---
© ২০২৬ Md Abu Sufyan · কোড: MIT লাইসেন্স · প্রকাশক: TechNova Bangladesh ও EcoTech Youth Alliance (যৌথ প্রকাশনা)
