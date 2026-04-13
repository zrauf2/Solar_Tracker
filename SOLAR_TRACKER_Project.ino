#include <Servo.h>

// Analog input pins
const int sensorLeftPin  = A0;
const int sensorRightPin = A1;
const int panelSensePin  = A2;

// Servo output pin
const int motorPin = 9;

// Servo object
Servo trackerServo;

// Starting position
int servoPosition = 90;

// Light sensor values
int leftValue = 0;
int rightValue = 0;

// Solar panel reading
int panelRaw = 0;
float panelVoltage = 0.0;

// Minimum difference before moving
const int deadZone = 20;

void setup() {
  trackerServo.attach(motorPin);
  trackerServo.write(servoPosition);
  Serial.begin(9600);
}

void loop() {
  // Read both light sensors
  leftValue = analogRead(sensorLeftPin);
  rightValue = analogRead(sensorRightPin);

  // Compare readings
  int error = rightValue - leftValue;

  // Adjust servo only when the difference is large enough
  if (error > deadZone && servoPosition < 180) {
    servoPosition++;
  } 
  else if (error < -deadZone && servoPosition > 0) {
    servoPosition--;
  }

  // Update servo position
  trackerServo.write(servoPosition);

  // Read solar panel voltage
  panelRaw = analogRead(panelSensePin);
  panelVoltage = (panelRaw * 5.0) / 1023.0;

  // Send values to Serial Monitor
  Serial.print("Left Sensor: ");
  Serial.print(leftValue);
  Serial.print(" Right Sensor: ");
  Serial.print(rightValue);
  Serial.print(" Panel Voltage: ");
  Serial.println(panelVoltage);

  delay(100);
}