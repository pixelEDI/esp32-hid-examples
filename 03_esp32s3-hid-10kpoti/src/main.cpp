
/*
        _          _ ______ _____ _____
       (_)        | |  ____|  __ \_   _|
  _ __  ___  _____| | |__  | |  | || |
 | '_ \| \ \/ / _ \ |  __| | |  | || |
 | |_) | |>  <  __/ | |____| |__| || |_
 | .__/|_/_/\_\___|_|______|_____/_____|
 | |
 |_|

https://links.pixeledi.eu
ESP32S3 HID USB | 10.2025


*/
#include "USB.h"
#include "USBHID.h"
#include "USBHIDConsumerControl.h"
#include <Arduino.h>

USBHIDConsumerControl Consumer;

const int POT_PIN = A2;
int lastLevel = -1;

void setup() {
  USB.begin();
  Consumer.begin();
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(POT_PIN, ADC_11db);
  delay(2000);
}

void loop() {
  int raw = analogRead(POT_PIN); // 0–4095
  int level = map(raw, 0, 4095, 0, 100);

  if (abs(level - lastLevel) >= 2) { // nur bei deutlicher Änderung reagieren
    if (level > lastLevel) {
      for (int i = lastLevel; i < level; i++) {
        Consumer.press(CONSUMER_CONTROL_VOLUME_INCREMENT);
        delay(5);
        Consumer.release();
        delay(5);
      }
    } else if (level < lastLevel) {
      for (int i = lastLevel; i > level; i--) {
        Consumer.press(CONSUMER_CONTROL_VOLUME_DECREMENT);
        delay(5);
        Consumer.release();
        delay(5);
      }
    }
    Serial.printf("Lautstärke: %d%%\n", level);
    lastLevel = level;
  }

  delay(50);
}
