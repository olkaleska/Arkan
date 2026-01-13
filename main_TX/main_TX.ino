#include "pinsTX.h"
#include "TX.h"
#include "GPS.h"
#include "sleep_manage.h"
#include "globals.h"
#include <Arduino.h>

bool GPS_find = 0;
bool msg_sented = 0;
bool Got_msg = 0;
bool Saw_msg = 0;
bool RX_ONN = 0;
String msg = "";
unsigned long startTime = 0;
long counter = 0;


void setup(){
  Serial.begin(115200);
  
  TX_Start();
  Serial.println("TX working");
  delay(5000);
  GPS_Start();
  Serial.println("GPS working");
  // delay(5000);
  // while (!get_gps_data()){
  //   Serial.println("No GPS connection");
  // }
  // Serial.println("Got GPS connection");
  // msg = form_msg();
  // Serial.println(msg);
  // // put your setup code here, to run once:
  // startTime = millis();
  // pinMode(LED_GREEN, OUTPUT);
  // pinMode(LED_RED, OUTPUT);
  // TX_send(msg);
  // Serial.println("msg sented");
  // configure_sleep();
}
// void setup() {
//   Serial.begin(9600);
//   Serial.println("BOOT OK");

// }

void loop() {
  delay(1000);
  // put your main code here, to run repeatedly:

  // // ортимуєм доні GPS, поки отримуєсм, блимаєм червоним
  if (!GPS_find){
    digitalWrite(LED_RED, millis() / 500 % 2);
    Serial.println("No GPS connection");
    if (get_gps_data()){
      GPS_find = 1;
      msg = form_msg();
      Serial.println(msg);
      TX_send(msg);
      Serial.println("GPS GOT connection");
    } 
  }

  // дані прийшли, але їх ще не переглянули, але вже 30 секунд пройшло -- скільки ше світити
  if (Saw_msg || (millis() - startTime > 30000)){
    Serial.println("I`m going to restart or sleep");
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, LOW);
    // esp_deep_sleep_start();
    // delay(10000);
    startTime = millis();
    GPS_find = 0;
    msg_sented = 0;
    Got_msg = 0;
    Saw_msg = 0;
  }
  // допоки не отримаєм інфу по тому, що екранчик побачили, приймаєм інфу
  // те, шо прийшло, але не побачили -- блимає зеленим і вже реалізовано в TX_send
  if (!Saw_msg && GPS_find){
    if (TX_Recive() == 1){
      Serial.println("They GOT the msg");
      // пвд отримали, але ще не позначили як прочитане
      digitalWrite(LED_GREEN, millis() / 500 % 2);
      digitalWrite(LED_RED, LOW);
      Got_msg = 1;
    } else if (TX_Recive() == 2){
      Serial.println("They SAW the msg");
      // як тільки отримали дані, шо вони переглянули
      digitalWrite(LED_GREEN, LOW);
      Saw_msg = 1;
    }
  }

  

  // якщо не вдалось знайти GPS, світим суто червноим 10 секунд, і виключаємось
  // if (!GPS_find && (millis() - startTime > 30000)){
  //   digitalWrite(LED_RED, HIGH);
  //   delay(10000);
  //   digitalWrite(LED_RED, LOW);
  //   digitalWrite(LED_GREEN, LOW);
  //   startTime = millis();
  //   GPS_find = 0;
  //   msg_sented = 0;
  //   Got_msg = 0;
  //   Saw_msg = 0;
  //   // esp_deep_sleep_start();
  //   // delay(10000);
  // }
  // counter ++;
}
