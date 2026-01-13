#include <SPI.h>
#include <LoRa.h>
// #include "OLED.h"
#include "pinsRX.h"
#include "globals.h"
#include <Arduino.h>


// ---- піни LoRa ----
// #define LORA_SCK   12
// #define LORA_MISO  13
// #define LORA_MOSI  11
// #define LORA_CS    10
// #define LORA_RST   9
// #define LORA_IRQ   8

bool RX_Start() {
// Стартуємо, налаштування
  // Serial.begin(115200);
  delay(2000); //???
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);
  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed!");
    while(1);
    return 0;
  }
  Serial.println("LoRa RX started");
  OLED_show("RX started", 2, 1);
  return 1;
}

int RX_resive_GPS() {
// парсимо отримання даних 
// якшо це gps -- вписуємо у нашу якусь змінну
// якщо є End, то пишемо з 3тього рядка інфу

// також ця функція відповідальна за абдейт інфи чи є зв'язок на екранчик

// маємо ретурн, шоб якшо є дані, то не знаю шо
   //шоб показати якість зв'язку
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String res = "";
    while (LoRa.available()) {
        res += (char)LoRa.read();
      }
    Serial.println(res);
    // int rssi = LoRa.packetRssi();
    // if (res == "End"){
    //   res = "For repeat, press Buttom";
    //   OLED_show(res, 4, 0);
    //     } else {
    //   OLED_show(res, 1, 1);
    //   // з 0 рядка і очистити попередній вивід
    //   }
  OLED_show(res, 2, 1);
  // OLED_signal_bars(rssi);
  // Mycounter ++;
  return 1;
  } else {
    return 0;
  //   Serial.print("Show to monitor that wasn't recived");
  //   OLED_show("Not resived", 4, 0);
  //   return 0;
  //   }
  // не робим елсе, бо застопорилось на старт
}
}


void RX_sent(String status){
  LoRa.idle();// RX → standby
  Serial.print("Now TX");
  LoRa.beginPacket();
    
  LoRa.print(status);
  LoRa.endPacket();

  Serial.println("Send:");
  Serial.println(status);

  LoRa.receive();//назад у RX
  Serial.print("RX again");
}
