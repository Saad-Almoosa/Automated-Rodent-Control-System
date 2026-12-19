#include <RH_ASK.h>
#include <SPI.h>  // Not actually used but needed to compile

RH_ASK rf_driver;

// Define the pins for directional buttons
#define BUTTON_FRONT 2
#define BUTTON_BACK 3
#define BUTTON_LEFT 4
#define BUTTON_RIGHT 5
#define ROTATE_LEFT 6    // Rotate motor to left
#define ROTATE_RIGHT 7   // Rotate Motor to the right
#define CHANGE_MODE 8    // Change mode
#define TRIGGER_LASER 9  // Trigger Laser

void setup() {
  Serial.begin(9600);  // Debugging only
  // Initialize the buttons as inputs
  pinMode(BUTTON_FRONT, INPUT_PULLUP);
  pinMode(BUTTON_BACK, INPUT_PULLUP);
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
  pinMode(ROTATE_LEFT, INPUT_PULLUP);
  pinMode(ROTATE_RIGHT, INPUT_PULLUP);
  pinMode(CHANGE_MODE, INPUT_PULLUP);
  pinMode(TRIGGER_LASER, INPUT_PULLUP);
  

  // Initialize the NRF24L01 module
  if (!rf_driver.init())
    Serial.println("init failed");
}

void loop() {
  const char *msg = "S";  // Default to STOP

  // Read button states and set the command
  if (digitalRead(BUTTON_FRONT) == LOW) {
    msg = "F";  // Move Forward
  } else if (digitalRead(BUTTON_BACK) == LOW) {
    msg = "B";  // Move Backward
  } else if (digitalRead(BUTTON_LEFT) == LOW) {
    msg = "L";  // Turn Left
  } else if (digitalRead(BUTTON_RIGHT) == LOW) {
    msg = "R";  // Turn Right
  }else if (digitalRead(ROTATE_LEFT) == LOW) {
    msg = "X";  // Rotate Motor Left
  }else if (digitalRead(ROTATE_RIGHT) == LOW) {
    msg = "Y";  // Rotate Motor Right
  }else if (digitalRead(CHANGE_MODE) == LOW) {
    msg = "C";  // Change Mode
  }else if (digitalRead(TRIGGER_LASER) == LOW) {
    msg = "D";  // Trigger Laser
  } else {
    msg = "S Stop Car";  // Stop
  }

  rf_driver.send((uint8_t *)msg, strlen(msg));
  rf_driver.waitPacketSent();
  Serial.println(msg);
  delay(300);  // Debounce delay
}