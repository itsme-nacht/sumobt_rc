
#include <MeMegaPi.h>

// MegaPi input pins
const int PIN_FORWARD  = A6;
const int PIN_BACKWARD = A7;
const int PIN_LEFT     = A8;
const int PIN_RIGHT    = A9;

// Motor connections
MeMegaPiDCMotor motor1(PORT2A);
MeMegaPiDCMotor motor2(PORT2B);

// Movement settings
const int DRIVE_SPEED = 160;
const int TURN_SPEED = 90;

// Motor control
void setMotors(int leftSpeed, int rightSpeed) {
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  motor1.run(leftSpeed);
  motor2.run(rightSpeed);
}

void stopMotors() {
  motor1.run(0);
  motor2.run(0);
}

void setup() {

  pinMode(PIN_FORWARD, INPUT);
  pinMode(PIN_BACKWARD, INPUT);
  pinMode(PIN_LEFT, INPUT);
  pinMode(PIN_RIGHT, INPUT);

  stopMotors();
}

void loop() {

  // Read ESP32 signals
  bool forwardPressed = digitalRead(PIN_FORWARD);
  bool backwardPressed = digitalRead(PIN_BACKWARD);
  bool leftPressed = digitalRead(PIN_LEFT);
  bool rightPressed = digitalRead(PIN_RIGHT);

  // Calculate forward/backward movement
  int throttle = 0;

  if (forwardPressed && !backwardPressed) {
    throttle = DRIVE_SPEED;
  }
  else if (backwardPressed && !forwardPressed) {
    throttle = -DRIVE_SPEED;
  }

  // Calculate turning movement
  int steering = 0;

  if (leftPressed && !rightPressed) {
    steering = TURN_SPEED;
  }
  else if (rightPressed && !leftPressed) {
    steering = -TURN_SPEED;
  }

  // Combine throttle and steering
  int leftMotorSpeed = throttle - steering;
  int rightMotorSpeed = throttle + steering;

  // Apply motor speeds
  if (throttle == 0 && steering == 0) {
    stopMotors();
  }
  else {
    setMotors(leftMotorSpeed, rightMotorSpeed);
  }
}
