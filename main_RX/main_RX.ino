#include "pinsRX.h"
#include "RX.h"
#include "OLED.h"
#include <Arduino.h>
#include <globals.h>

// int packetCounter = 0;
// const int packetGoal = 3;
bool Got_GPS = 0;
bool msg_sent = 0;
bool Buttom_presed = 0;
unsigned long startTime = 0;

void setup() {
  Serial.begin(115200);
  // packetCounter = 0;
  OLED_Start();
  RX_Start();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  startTime = millis();
  
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:
  if (!Got_GPS){
    if (RX_resive_GPS()){
      Got_GPS = 1;
      Serial.print("Got GPS");
    }
  }

  if (!msg_sent && Got_GPS){
    RX_sent("Got");
    msg_sent = 1;
    Serial.print("Sent Got");
  }

  if (digitalRead(BUTTON_PIN) == LOW && Got_GPS) {
    RX_sent("Someone saw info");
  }

// шоб міг знов чекати отримання gps
  if (millis() - startTime > 50000){
    Got_GPS = 0;
    msg_sent = 0;
    Serial.print("Sent Got");
    startTime = millis();

  }
}
