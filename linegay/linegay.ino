#include <QTRSensors.h>
#include <ESP32Servo.h>

#include <PID_v2.h>  // https://github.com/br3ttb/Arduino-PID-Library
#include <Adafruit_NeoPixel.h>



double timer;

double servoL = 142;  //0
double servoR = 18;   //142
int motorfreq;
const int motorpinR = 23;
const int motorpinL = 22;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];
uint16_t rawvalues[SensorCount];
const int button = 34;
const int servoPin = 18;
int max_speed = 80;
int min_speed = 15;
int normal_speed = 80;
double Input, Output;
double Setpoint = 3500;
double Kp = 0.022, Ki = 0.0001, Kd = 0;
bool is_running = HIGH;


int S3 = 21;
int S2 = 19;
int sensorOut = 35;

PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

const int argb_pin = 17;
Adafruit_NeoPixel strip(9, argb_pin, NEO_GRB + NEO_KHZ800);
// Sensor setup
QTRSensors qtr;

// Servo object
Servo myservo;











TaskHandle_t Task1;








void setup() {
  strip.begin();  // INITIALIZE NeoPixel strip object (REQUIRED)
  strip.setBrightness(255);
  delay(500);

  uint32_t yellow = strip.Color(185, 181, 74);
  uint32_t white = strip.Color(255, 255, 255);
  strip.setPixelColor(0, yellow);
  strip.setPixelColor(1, yellow);
  for (int i = 2; i < 9; i++) {
    strip.setPixelColor(i, white);
  }
  strip.show();

  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  pinMode(button, INPUT);

  pinMode(motorpinR, OUTPUT);
  pinMode(motorpinL, OUTPUT);
  pinMode(2, OUTPUT);
  ESP32PWM::allocateTimer(0);  // allocateTimers
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myservo.setPeriodHertz(333);                                                         // set hz to 333hz
  myservo.attach(servoPin, 1000, 2000);                                                // setup servo
  qtr.setTypeRC();                                                                     // set sensor type RC
  qtr.setSensorPins((const uint8_t[]){ 4, 13, 14, 27, 26, 25, 33, 32 }, SensorCount);  // set sensor pins
  qtr.setEmitterPin(16);

  // set emitter pin
  //xTaskCreatePinnedToCore(loop2, "Task1", 10000, NULL, 1, &Task1, 1);




  myservo.write(servoR);
  delay(1000);
  myservo.write(servoL);
  delay(1000);
  myservo.write(100);
  Serial.begin(9600);
  delay(500);
  Serial.println("starting up");

  digitalWrite(2, HIGH);



  for (uint16_t i = 0; i < 400; i++) {
    qtr.calibrate();
    delay(1);
  }
  digitalWrite(2, LOW);
  delay(500);
  int result_isbad = 0;
  for (uint8_t i = 0; i < SensorCount; i++) {


    int cal_result = qtr.calibrationOn.maximum[i] - qtr.calibrationOn.minimum[i];
    if (cal_result < 300) {
      for (uint8_t x = -1; x < i; x++) {
        digitalWrite(2, HIGH);
        delay(250);
        digitalWrite(2, LOW);
        delay(1000);
      }
      delay(1000);
    }
  }
  Serial.println();

  // print the calibration maximum values measured when emitters were on


  myPID.SetOutputLimits(-max_speed, max_speed);

  myservo.write(100);
  myPID.SetSampleTime(10);
  myPID.SetMode(AUTOMATIC);
  analogWrite(motorpinR, normal_speed);
  analogWrite(motorpinL, normal_speed);
  qtr.setTimeout(3000);
}






void loop() {
  if (digitalRead(button) == HIGH) {
    Input = qtr.readLineBlack(sensorValues);
    if ((millis() - timer) >= 5000) {
      qtr.read(rawvalues);
      if (rawvalues[0] > 750 && rawvalues[7] > 750) {
        analogWrite(motorpinR, 0);
        analogWrite(motorpinL, 0);
        delay(5000);
      }else{
        if (rawvalues[0] > 1000 && normal_speed == 80 && Input < 2500) {
        normal_speed = 60;
      } else if (rawvalues[0] >  1000 && normal_speed == 60 && Input < 2500) {
        normal_speed = 80;
      }

      }
      
    }




    myPID.Compute();
    analogWrite(motorpinR, constrain(normal_speed - Output, min_speed, max_speed));
    analogWrite(motorpinL, constrain(normal_speed + Output, min_speed, max_speed));

    int reversedAngle = map(Output, -max_speed, max_speed, servoL, servoR);

    myservo.write(reversedAngle);








    delay(10);

  } else {
    timer = millis();
    analogWrite(motorpinR, 0);
    analogWrite(motorpinL, 0);
    delay(10);
  }
}
