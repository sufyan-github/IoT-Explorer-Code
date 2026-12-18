// গোপন তথ্য: এই ফাইল কারও সঙ্গে ভাগ কোরো না, অনলাইনে তুলো না (অধ্যায় ৩৪.৩, ৩৫.৮)
#pragma once
const char *WIFI_SSID = "YOUR_WIFI_NAME";
const char *WIFI_PASS = "YOUR_WIFI_PASSWORD";
// ThingSpeak: চ্যানেল ১ = মাপ পাঠানো, চ্যানেল ২ = আদেশ আনা (৩৫.৭)
const char *TS_DATA_WRITE_KEY = "XXXXXXXXXXXXXXXX";   // চ্যানেল ১-এর Write API Key
const char *TS_CMD_CHANNEL    = "0000000";            // চ্যানেল ২-এর নম্বর
const char *TS_CMD_READ_KEY   = "XXXXXXXXXXXXXXXX";   // চ্যানেল ২-এর Read API Key
