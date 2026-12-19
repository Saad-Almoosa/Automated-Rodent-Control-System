#include <Stepper.h>
#include <TinyGPS++.h>
#include <RH_ASK.h>
#include <SPI.h>  // Not actualy used but needed to compile

RH_ASK driver;

bool autoMode = true;
// Define the pins for L298N Motor rf_driver
#define IN1 10
#define IN2 5
#define IN3 4
#define IN4 3
#define ENA 9  // PWM pin for Motor A speed control
#define ENB 2  // PWM pin for Motor B speed control

unsigned long lastPIRSend = 0;
unsigned long pirInterval = 500;

int minDistance = 5;   // set minimum distance threshold in cm
int maxDistance = 50;  // set maximum distance threshold in cm

int moveDirection = 1;   // Set the initial movement direction as 1 or -1
int laserOnTime = 3000;  // Set laser on time in case of target in milliseconds

// Define the pins for Ultrasonic Sensor
#define TRIG_PIN 8
#define ECHO_PIN 7

// Define the pins for Stepper Motor
#define STEPPER_PIN1 43
#define STEPPER_PIN2 45
#define STEPPER_PIN3 47
#define STEPPER_PIN4 49

// PIR Motion Sensors
#define PIR_FRONT 23
#define PIR_BACK 25
#define PIR_LEFT 27
#define PIR_RIGHT 29

// Laser
#define LASER 31

unsigned long lastScanTime = 0;     // Variable to hold last scan time for stepper
unsigned long nextScanTime = 5000;  // Next scan time to avoid keep moving the stepper

// Create objects for GPS and Stepper Motor
TinyGPSPlus gps;

#define STEPS_PER_REVOLUTION 2050  // Keep this value in multiple of 10
int currentSteps = 0;              // Variable to hold current step value
// Create a Stepper object.
// Note: The pin order here is set as per your earlier configuration.
Stepper stepper(STEPS_PER_REVOLUTION, STEPPER_PIN1, STEPPER_PIN3, STEPPER_PIN2, STEPPER_PIN4);
// Variables
char command = 'S';  // Default command is Stop
bool objectDetected = false;
float objectAngle = 0;
int motorSpeed = 150;  // Speed value (0-255) for PWM control

void setup() {
  Serial.begin(9600);
  // Initialize motor pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Initialize Ultrasonic Sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LASER, OUTPUT);

  pinMode(PIR_FRONT, INPUT);
  pinMode(PIR_BACK, INPUT);
  pinMode(PIR_LEFT, INPUT);
  pinMode(PIR_RIGHT, INPUT);

if (!driver.init())
  Serial.println("init failed");


  // Initialize GSM and GPS using Hardware Serial
  Serial2.begin(9600);  // GSM module connected to Serial2 (TX1/RX1)
  Serial1.begin(9600);  // GPS module connected to Serial1 (TX2/RX2)

  delay(1000);

  Serial2.println("AT");  //Handshaking with SIM900
  updateSerial();

  Serial2.println("AT+CMGF=1");  // Configuring TEXT mode
  updateSerial();
  Serial2.println("AT+CNMI=1,2,0,0,0");  // Decides how newly arrived SMS messages should be handled
  updateSerial();

  // Set the motor speed (RPM). Adjust as necessary.
  stepper.setSpeed(10);

  // Set initial motor speed
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  Serial.println("Starting");
}

void loop() {
  // Receive command from the remote

    // check for incoming radio signal
checkRadioSignal();

  // Scan surroundings with Ultrasonic Sensor
  if(autoMode) {
      // Scan surroundings with Ultrasonic Sensor
    scanSurroundings();
  } 
  

  

  if (millis() - lastPIRSend >= pirInterval) {
    sendPIRStatus();
    lastPIRSend = millis();
  }
}
void updateSerial() {
  customDelay(50);
  String completeMsg;
  while (Serial2.available()) {
    //msg += (char)Serial2.read();
    completeMsg = Serial2.readStringUntil('\n');
    Serial.print("Received:");
    Serial.println(completeMsg);
  }
}
void checkRadioSignal() {
  uint8_t buf[5];
  uint8_t buflen = sizeof(buf);

  if (driver.recv(buf, &buflen)) {
    buf[buflen] = '\0';  // Null-terminate the received message
    Serial.print("Received: ");
    Serial.println((char*)buf);

    char command = buf[0];  // Get the first character

  

    switch (command) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopCar(); break;
      case 'X': rotateStepperMotorLeft(); break; // Rotate Stepper motor left
      case 'Y': rotateStepperMotorRight(); break; // Rotate Stepper motor right
      case 'C': autoMode = !autoMode;  // Toggle auto mode
                Serial.print("Auto Mode: ");
                Serial.println(autoMode ? "ON" : "OFF");
                break;
      case 'D': digitalWrite(LASER, HIGH);  // Trigger laser
                customDelay(laserOnTime);  // Wait for the laser on time
                digitalWrite(LASER, LOW);   // Turn off laser
                break;

    }
  }
}




void rotateStepperMotorLeft() {
  int stepsToMove = 100;
  stepper.step(-stepsToMove);          // Move left (counterclockwise)
  
  Serial.println("Stepper Rotated Left");
  customDelay(100);
}

void rotateStepperMotorRight() {
  int stepsToMove = 100;
  stepper.step(stepsToMove);           // Move right (clockwise)
 
  Serial.println("Stepper Rotated Right");
  customDelay(100);
}


void moveForward() {
  Serial.println("Move Forward");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void moveBackward() {
  Serial.println("Move Backward");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void turnLeft() {
  Serial.println("Turn Left");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void turnRight() {
  Serial.println("Turn Right");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void stopCar() {
  Serial.println("Stop Moving");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
void customDelay(int waitTime) {
  unsigned long cTime = millis();  // Note current time
  while ((millis() - cTime) < waitTime) {
    checkRadioSignal();  // keep checking for radio signal
    delay(5);
  }
}
void scanSurroundings() {
  objectDetected = false;
  if (digitalRead(PIR_FRONT) || digitalRead(PIR_BACK) || digitalRead(PIR_LEFT) || digitalRead(PIR_RIGHT)) {
    Serial.print("Pir Front:");
    Serial.print(digitalRead(PIR_FRONT));
    Serial.print(", Pir Back:");
    Serial.print(digitalRead(PIR_BACK));
    Serial.print(", Pir Left:");
    Serial.print(digitalRead(PIR_LEFT));
    Serial.print(", Pir Right:");
    Serial.println(digitalRead(PIR_RIGHT));

    bool oneScan = false;  // Flag to check if stepper has made one full rotation or not
    
    while (objectDetected == false && (millis() - lastScanTime) > nextScanTime) {  // Check if enough time has passed and pir detected motion scan again
      if (currentSteps == STEPS_PER_REVOLUTION) {
        if (oneScan)                           // If we have scanned in reverse and completed that cyclel nothing here stop the motor
          return;                              // Stop the loop
        moveDirection = moveDirection * (-1);  // Multiply the direction with -1 to reverse it
        currentSteps = 0;                      // Reset current steps

        oneScan = true;  // Set the flag to indicate now we will scan in reverse
      }
      stepper.step(moveDirection * 10);
      currentSteps += 10;  // Increase step count with same amout we are rotating stepper\
      customDelay(100);
      long distance = getDistance();
      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.println(" cm");
      // check if distance is within range
      if (distance >= minDistance && distance <= maxDistance && objectDetected == false) {  // If object is within 50 cm
        objectDetected = true;
        digitalWrite(LASER, HIGH);  // Turn on laser
        customDelay(laserOnTime);   // Wait for the laser on time
        digitalWrite(LASER, LOW);   // Turn off laser
        lastScanTime = millis();    // Note current scan time
      }
      checkRadioSignal();  // keep checking for radio signal
    }
  }
}
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 40000);  // 40ms timeout
  if (duration == 0) {
    return -1;  // No echo received
  }
  long distance = (duration / 2) / 29.1;  // Convert to cm
  return distance;
}
void aimLaser(float angle) {
  stepper.step(angle);  // Rotate to the detected angle
  // Activate laser (add laser control code here)
}

void checkSMS() {
  if (Serial2.available()) {
    String sms = Serial2.readString();
    if (sms.indexOf("LOCATION") != -1) {
      sendLocation();
    }
  }
}

void sendLocation() {
  while (Serial1.available() > 0) {
    gps.encode(Serial1.read());
  }
  if (gps.location.isValid()) {
    Serial.println("Sending Message");

    String url = "http://maps.google.com/maps?q=" + String(gps.location.lat(), 6) + "," + String(gps.location.lng(), 6);
    Serial2.println("AT+CMGF=1");  // Set SMS mode to text
    delay(1000);
    Serial2.println("AT+CMGS=\"+92301xxx\"");  // Replace with your phone number
    delay(1000);
    Serial2.print("Car Location: ");
    Serial2.print(url);
    delay(1000);
    Serial2.write(26);  // Send CTRL+Z to end SMS
  } else {
    Serial.println("Sending Message");

    String url = "Location Not available";
    Serial2.println("AT+CMGF=1");  // Set SMS mode to text
    delay(1000);
    Serial2.println("AT+CMGS=\"+92301xxx\"");  // Replace with your phone number
    delay(1000);
    Serial2.print("Car Location: ");
    Serial2.print(url);
    delay(1000);
    Serial2.write(26);  // Send CTRL+Z to end SMS
  }
}

void sendPIRStatus() {
  String data = "PIR:";  // Prefix to identify PIR message
  data += "F=" + String(digitalRead(PIR_FRONT)) + ",";
  data += "B=" + String(digitalRead(PIR_BACK)) + ",";
  data += "L=" + String(digitalRead(PIR_LEFT)) + ",";
  data += "R=" + String(digitalRead(PIR_RIGHT));

  const char* msg = data.c_str();  // Convert to char*

  driver.send((uint8_t*)msg, strlen(msg));
  driver.waitPacketSent();

  Serial.print("PIR Sent: ");
  Serial.println(data);
  
}


