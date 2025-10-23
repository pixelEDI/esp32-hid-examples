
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
#include "USBHIDKeyboard.h"
#include <Arduino.h>

USBHIDKeyboard Keyboard;

void setup() {
  USB.begin();
  Keyboard.begin();
  delay(2000);
  Keyboard.println("usb hid startet");
}

void loop() {
  delay(5000);
  Keyboard.println("hello pixeledi");
}
