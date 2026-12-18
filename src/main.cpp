#include <Arduino.h>
#include <MeMegaPi.h>
#include <MeBluetooth.h>





MeMegaPiDCMotor motor1(PORT2A);
MeMegaPiDCMotor motor2(PORT2B);


const int motorSpeed_initial = 150; // Maximum speed for the motors
const int motorSpeed_attack = 255;
int chosenSpeed = motorSpeed_initial; // Maximum speed for the motors in autonomous mode
void moveForward(int speed) {
  motor1.run(speed);
  motor2.run(speed);
}


void moveBackward(int speed) {
  motor1.run(-speed);
  motor2.run(-speed);
}


void moveLeft(int speed) {
  motor1.run(-speed);
  motor2.run(speed);
}



void moveRight(int speed) {
  motor1.run(speed);
  motor2.run(-speed);
}



void setup() {
  Serial3.begin(115200);
  // put your setup code here, to run once:
  
}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial3.available()) {
    char command = Serial3.read();
    
    switch (command) {
      case 'A':
        chosenSpeed = motorSpeed_attack;
        break;
      case 'I':
        chosenSpeed = motorSpeed_initial;
        break;
    
      case 'F':
        moveForward(chosenSpeed);
        break;
      case 'B':
        moveBackward(chosenSpeed);
        break;
      case 'L':
        moveLeft(chosenSpeed);
        break;
      case 'R':
        moveRight(chosenSpeed);
        break;
      case 'S':
        motor1.stop();
        motor2.stop();
        break;
      default:
        // Unknown command, stop the motors
        
        break;
    }
  }
}

// put function definitions here:
