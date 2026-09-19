






//edison science corner
#include <ESP32Servo.h>


const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];
float Kp = .2;
float Ki = 0;
float Kd = .1;
int P;
int I;
int D;
int lastError = 0;
boolean onoff = true;

const uint8_t maxspeeda = 250;
const uint8_t maxspeedb = 250;
const uint8_t basespeeda = 100;
const uint8_t basespeedb = 100;


int mode = 8;
int aphase = 9;
int aenbl = 6;
int bphase = 5;
int benbl = 3;
float servo_position = 80 / 2;

int buttoncalibrate = 17;  //pin A3
int buttonstart = 2;
Servo myservo;
void setup() {
  
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myservo.setPeriodHertz(333);  // standard 50 hz servo
  myservo.attach(4, 1000, 2000);



  myservo.write(100);
  delay(10000);
  myservo.write(80);
  delay(500);
  myservo.write(servo_position);
  delay(3000);
}



void loop() {


  
}

