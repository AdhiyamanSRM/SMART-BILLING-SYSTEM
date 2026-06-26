#include <NewPing.h>
#include <AFMotor.h>

// Ultrasonic sensor pins
#define TRIGGER_PIN A4
#define ECHO_PIN A2
#define MAX_DISTANCE 50

// IR sensor pins
#define irLeft A5  
#define irRight A0

// Motor speed
#define MOTOR_SPEED 130

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

// Define motors (Adafruit L293D motor shield)
AF_DCMotor motor1(1, MOTOR12_1KHZ);
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ);
AF_DCMotor motor4(4, MOTOR34_1KHZ);

void setup() {
  Serial.begin(9600);
  pinMode(irLeft, INPUT);
  pinMode(irRight, INPUT);

  motor1.setSpeed(MOTOR_SPEED);
  motor2.setSpeed(MOTOR_SPEED);
  motor3.setSpeed(MOTOR_SPEED);
  motor4.setSpeed(MOTOR_SPEED);
}

void loop() {
  int leftIR = digitalRead(irLeft);
  int rightIR = digitalRead(irRight);
  int distance = getDistance();

  Serial.print("Left IR: "); Serial.print(leftIR);
  Serial.print(" | Right IR: "); Serial.print(rightIR);
  Serial.print(" | Distance: "); Serial.println(distance);

  // Stop if obstacle is detected
  if (distance <= 15) {
    Stop();
    return;
  }

  // === Line following logic ===
  // Assuming IR = 0 means black line detected
  if (leftIR == 0 && rightIR == 0) {
    moveForward();   // both on black line
  } 
  else if (leftIR == 0 && rightIR == 1) {
    moveLeft();      // right sensor off line → turn left
  } 
  else if (leftIR == 1 && rightIR == 0) {
    moveRight();     // left sensor off line → turn right
  } 
  else {
    Stop();          // both off line → stop
  }
}

// === Distance function ===
int getDistance() {
  delay(50);
  int cm = sonar.ping_cm();
  if (cm == 0) cm = 100; // treat no reading as "no obstacle"
  return cm;
}

// === Motor functions ===
void Stop() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void moveForward() {
  // Corrected: all motors move forward
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void moveRight() {
  // Turn right: left motors forward, right motors backward
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void moveLeft() {
  // Turn left: right motors forward, left motors backward
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

