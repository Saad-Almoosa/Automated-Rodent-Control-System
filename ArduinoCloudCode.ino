#include <WiFi.h>
#include "thingProperties.h"

#include <RH_ASK.h>
#include <SPI.h> // Required by RH_ASK

// Use GPIO 27 as receiver pin (change if needed)

RH_ASK driver(2000, 27, 32, 33); 
void setup() {

  // Manual WiFi connection
  

 Serial.begin(9600);
  
if (!driver.init()) {
    Serial.println("Receiver init failed");
  } else {
    Serial.println("Receiver init success");
  }
  // Arduino Cloud setup
  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  // Initialize 433MHz receiver
  
}

void loop() {
  ArduinoCloud.update();

  uint8_t buf[32];
  uint8_t buflen = sizeof(buf);

  if (driver.recv(buf, &buflen)) {
    buf[buflen] = '\0';
    String message = String((char*)buf);

    Serial.print("Received: ");
    Serial.println(message);

    if (message.startsWith("PIR:")) {
      int f = message.indexOf("F=");
      int b = message.indexOf("B=");
      int l = message.indexOf("L=");
      int r = message.indexOf("R=");

      if (f != -1 && b != -1 && l != -1 && r != -1) {
        pirFront = message.charAt(f + 2) == '1';
        pirBack = message.charAt(b + 2) == '1';
        pirLeft = message.charAt(l + 2) == '1';
        pirRight = message.charAt(r + 2) == '1';

        Serial.print("Front: "); Serial.print(pirFront);
        Serial.print(", Back: "); Serial.print(pirBack);
        Serial.print(", Left: "); Serial.print(pirLeft);
        Serial.print(", Right: "); Serial.println(pirRight);
      }
    } else {
      Serial.print("Remote command: ");
      Serial.println(message);
    }
  }
}
