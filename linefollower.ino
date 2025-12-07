//Line Follower Robot

#include <AFMotor.h>
#include <Servo.h>

#define left A0  //defined left and right IR sensors using A0 and A1 pins
#define right A1
unsigned long stopStartTime = 0;
bool timerRunning = false;
bool prevBothBlack = false;
const unsigned long Duration_Time = 5000; //Timer duration in milisec

Servo myServo;
AF_DCMotor motor1(1, MOTOR12_1KHZ); //Initialized each motors in each motor driver port
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ);
AF_DCMotor motor4(4, MOTOR34_1KHZ);
// int i = 0;

void setup() {
  
  myServo.attach(10);
  pinMode(left,INPUT);
  pinMode(right,INPUT);
  Serial.begin(9600);
  
}

void loop(){
  Serial.println(millis()-stopStartTime); //debug timer count

  // Serial.println(digitalRead(left));   //debug IR sensor output
  
  // Serial.println(digitalRead(right));

  
  if(digitalRead(left)==0 && digitalRead(right)==0){    //checks if both sensors detects color white
    // Move forward 
    motor1.run(FORWARD);
    motor1.setSpeed(110); // Run Speed from 0 to 255
    motor2.run(FORWARD); 
    motor2.setSpeed(110);
    motor3.run(FORWARD);
    motor3.setSpeed(110);
    motor4.run(FORWARD);
    motor4.setSpeed(110);
  }
  //Compare to sensors
  else if(digitalRead(left)==0 && !digitalRead(right)==0){    //checks if right sensor detects color black
    //turn right 
    motor1.run(FORWARD);
    motor1.setSpeed(150);
    motor4.run(FORWARD);
    motor4.setSpeed(150);
    motor3.run(BACKWARD);
    motor3.setSpeed(110);
    motor2.run(BACKWARD);
    motor2.setSpeed(110);
    
  }
  //Compare to sensors
  else if(!digitalRead(left)==0 && digitalRead(right)==0){  //checks if left sensor detects color black
    //Turn left
    motor1.run(BACKWARD);
    motor1.setSpeed(110);
    motor4.run(BACKWARD);
    motor4.setSpeed(110);
    motor3.run(FORWARD);
    motor3.setSpeed(150);
    motor2.run(FORWARD);
    motor2.setSpeed(150);
   
  }
  //No signals
  else if(!digitalRead(left)==0 && !digitalRead(right)==0){   //checks if both detects color black
  
    //Stop 
    motor1.run(RELEASE);
    motor1.setSpeed(0);
    motor2.run(RELEASE);
    motor2.setSpeed(0);
    motor3.run(RELEASE);
    motor3.setSpeed(0);
    motor4.run(RELEASE);
    motor4.setSpeed(0);
    timerRunning = true;
    
    prevBothBlack = true;

    if (timerRunning) {     //Starts a 5 second timer when robot completely stops

      if (stopStartTime == 0) stopStartTime = millis();
      
    if (millis() - stopStartTime >= Duration_Time) {
      
      for(int i = 100;i>=0;i--){    //Servo motor raises the lid
        myServo.write(i);
        delay(10);
      }

      delay(7000);
      
      for(int i=0;i<=100;i++){    //Servo motor closes lid after 7s delay
        myServo.write(i);
        delay(20);
      }
      
      
      stopStartTime = 0;
      timerRunning = false;
    }
  }
  }
  
  if(digitalRead(left)==0 || digitalRead(right)==0) {
    stopStartTime = 0;
    prevBothBlack = false;
  }

}