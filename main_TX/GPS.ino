#include <TinyGPSPlus.h>
#include "pinsTX.h"
#include "globals.h"
#include <Arduino.h>

// #define GPS_RX 16
// #define GPS_TX 17

// #define GPS_TX_PIN 7
// #define GPS_RX_PIN 6

TinyGPSPlus gps;
// unsigned long timestamp;
float lat = 0;
float lng = 0;

// Setup the Serial monitor and GPS
void GPS_Start(){
  // Serial.begin(115200);
  Serial.println("Wait ...");
  Serial1.begin(9600, SERIAL_8N1, GPS_TX, GPS_RX);
}

// Main loop to get GPS data
// void loop() {
//   get_gps_data();
//   delay(5000);  // Wait for 5 seconds before getting new data
// }

// void GPS_OFF(){};
// Function to get GPS data
int get_gps_data(){
  // delay(5000);
  Serial.println("Getting GPS data: ");
  while (Serial1.available() > 0) {
    gps.encode(Serial1.read());
  }
  // Check if GPS location is valid
  if (gps.location.isValid()) {
    lat = gps.location.lat();
    lng = gps.location.lng();
    Serial.print("Latitude = ");
    Serial.println(lat, 6);
    Serial.print("Longitude = ");
    Serial.println(lng, 6);

  } else {
    Serial.println(F("Invalid GPS data"));
    return 0;
  }
  Serial.println();
  return 1;
}

String form_msg(){
    String msg = "lat: " + String(lat, 6) + "\nlng: " + String(lng, 6);
    return msg;
}
