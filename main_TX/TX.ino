#include <SPI.h>
#include <LoRa.h>
#include <Arduino.h>
#include "pinsTX.h"
#include "globals.h"
// ---- піни LoRa ----
// краща
// #define LORA_SCK   12
// #define LORA_MISO  13
// #define LORA_MOSI  11
// #define LORA_CS    10
// #define LORA_RST   9
// #define LORA_IRQ   8


void TX_Start() {
  Serial.begin(9600);
  delay(2000);
  Serial.println("1");
  // 1️⃣ Налаштування SPI
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  Serial.println("2");
  // 2️⃣ Вказуємо піни LoRa
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);
  Serial.println("3");
  // 3️⃣ Запуск LoRa
  if (!LoRa.begin(433E6)) {   // 433 MHz
    Serial.println("LoRa init failed!");
    while (1);
  }

  Serial.println("LoRa TX started");
}

void TX_send(String text) {
  Serial.println("Sending packet...");

  LoRa.beginPacket();        // 🔹 початок пакета
  LoRa.print(text); //це наш текст пакета
  // більший пакет → довше в ефірі
  // більше шансів помилки
  // більше споживання енергії -- якшо буде бракувати будем ділити
  LoRa.endPacket();          // 🔹 відправка

  delay(1000);
}

// int Switch_to_RX(){

// }

int TX_Recive(){
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String msg = "";
    while (LoRa.available()) {
      msg += (char)LoRa.read();
    }

    if (msg == "Got") {
      Serial.println("GPS received!");
      Got_msg = 1;
      digitalWrite(LED_GREEN, millis() / 500 % 2);
      return 1;
      // digitalWrite(LED_GREEN, HIGH);
      // while (1); // зупиняємось
    }

    if (msg == "Someone saw info") {
      Serial.println("Someone saw info");
      Saw_msg = 1;
      digitalWrite(LED_GREEN, HIGH);
      // while (1); // зупиняємось
      return 2;
    }
  }
}
