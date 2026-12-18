void show(int state) {
  switch (state) {
    case 0: Serial.println("সবুজ");
    case 1: Serial.println("হলুদ");
    case 2: Serial.println("লাল"); break;
  }
}                                      // show(0) তিনটিই ছাপে!
