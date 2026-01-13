#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "pinsRX.h"
#include <Arduino.h>

#define SCREEN_WIDTH 128 // Розмір екрану
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C // Адреса OLED (зазвичай 0x3C)

// Об'єкт дисплея
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT,&Wire,-1);

void OLED_Start() {
  // Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT,&Wire,-1);
  // Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL);  // SDA, SCL

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found");
    while (1);
  }

  Serial.println("OLED is working");
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("OLED ready!");
  display.println("0x3fce289, 0x116c\n");
  display.println("0x3fce289, 0x116c\n");
  display.println("0x3fce289, 0x116c\n");
  display.display();   // ⚠️ ОБОВʼЯЗКОВО
}

void OLED_show(String text, int y, int clearDisplay){
// void OLED_show(const String& text, int y, int clearDisplay){
  if (clearDisplay)
    {
      display.clearDisplay();
      }
  display.setCursor(0, y * 14);
  display.println(text);
  display.display(); 
}

// void OLED_signal_bars(rssi){
//   int bars = 0;

//   if (rssi > -70) bars = 4;
//   else if (rssi > -85) bars = 3;
//   else if (rssi > -100) bars = 2;
//   else if (rssi > -115) bars = 1;

//   int x = 100;   // правий верхній кут
//   int y = 0;

//   for (int i = 0; i < 4; i++) {
//     if (i < bars) {
//       display.fillRect(x + i * 6, y + (12 - i * 3), 4, i * 3 + 3, SSD1306_WHITE);
//     } else {
//       display.drawRect(x + i * 6, y + (12 - i * 3), 4, i * 3 + 3, SSD1306_WHITE);
//     }
//   }
// }

