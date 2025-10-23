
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

sudo pacman -S evtest
sudo evtest

*/

#include "USB.h"
#include "USBHID.h"
#include "USBHIDConsumerControl.h"
#include <Arduino.h>

USBHIDConsumerControl Consumer;

void setup() {
  USB.begin();
  Consumer.begin();
  delay(2000);
}

void loop() {
  // von 0% auf 50% hoch
  for (int i = 0; i < 20; i++) {
    Consumer.press(CONSUMER_CONTROL_VOLUME_INCREMENT);
    delay(10);
    Consumer.release();
    delay(30);
  }

  delay(2000);

  // von 50% auf 0% runter
  for (int i = 0; i < 20; i++) {
    Consumer.press(CONSUMER_CONTROL_VOLUME_DECREMENT);
    delay(10);
    Consumer.release();
    delay(30);
  }

  delay(5000);
}
