#include <QTRSensors.h>
#include <ESP32Servo.h>






const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];

const int servoPin = 4;

// PID parameters (tune for optimal performance)
const double Kp = 0.10;
const double Ki = 0.0;
const double Kd = 0;
int prevError = 0;
int result;
// Sensor setup
QTRSensors qtr;

// Servo object
Servo myservo;

// Global variables
// Array to store sensor readings
double error = 0.0;
double integral = 0.0;
double derivative = 0.0;
double output = 0.0;

void setup() {
  ESP32PWM::allocateTimer(0);  // allocateTimers
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myservo.setPeriodHertz(333);                                                          // set hz to 333hz
  myservo.attach(servoPin, 1000, 2000);                                                 // setup servo
  qtr.setTypeRC();                                                                      // set sensor type RC
  qtr.setSensorPins((const uint8_t[]){ 17, 25, 33, 32, 19, 21, 18, 23 }, SensorCount);  // set sensor pins
  qtr.setEmitterPin(27);                                                                // set emitter pin
  // try servo max range
  myservo.write(40);
  delay(1000);
  myservo.write(160);
  delay(1000);
  myservo.write(100);
  Serial.begin(9600);
  delay(500);
  Serial.println("starting up");



  for (uint16_t i = 0; i < 400; i++) {
    qtr.calibrate();
    delay(2);
  }



  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(qtr.calibrationOn.minimum[i]);
    Serial.print(' ');
  }
  Serial.println();


  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print(qtr.calibrationOn.maximum[i]);
    Serial.print(' ');
  }
  Serial.println();
  Serial.println();
  
  myservo.write(70);
  delay(250);
  myservo.write(130);
  delay(250);
  myservo.write(100);


}

void loop() {

  uint16_t position = qtr.readLineBlack(sensorValues);
  error = 3500 - position;

  // Calculate sum of past errors
  integral += error;

  // Calculate rate of change of error
  derivative = error - prevError;
  prevError = error;

  // Calculate PID output
  output = (Kp * error) + (Ki * integral) + (Kd * derivative);


  result = convertOutputWideRange(output);
  if (result >= 40 && result <=160){
    myservo.write(result);
  }
  
  Serial.print(result);



  Serial.print(" ");

  Serial.print(output);
  Serial.print(" ");
  Serial.println(error);
 
  delay(10);
}


int convertOutputWideRange(int value) {
  // convert number from PID to servo rage values
  if (value < 0) {

    value = map(value, -4000, 0, 100, 160);
  } else {
    value = map(value, 0, 4000, 40, 100);
  }

  return value;
}