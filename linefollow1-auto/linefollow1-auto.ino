#include <QTRSensors.h>
#include <ESP32Servo.h>
#include "BluetoothSerial.h"
#include <PID_v2.h>  // https://github.com/br3ttb/Arduino-PID-Library
#include <Adafruit_NeoPixel.h>


#include <ESP32Servo.h>

ESP32PWM pwm_l;
ESP32PWM pwm_r;
BluetoothSerial SerialBT;
double timer = millis();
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
const int max_speed = 255;
const int min_speed = 10;
int normal_speed = 200;
double Input, Output;
double Setpoint = 3500;
double Kp = 0.063, Ki = 0.00001, Kd = 0;
bool is_running = HIGH;
int reversedAngle;
bool on_end = LOW;


int S3 = 21;
int S2 = 19;
int sensorOut = 35;
const int argb_pin = 17;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);
Adafruit_NeoPixel strip(23, argb_pin, NEO_GRB + NEO_KHZ800);

// Sensor setup
QTRSensors qtr;

// Servo object
Servo myservo;

void loop24(void* pvParameters) {
  for (;;) {

    if (SerialBT.available()) {
      String text = SerialBT.readStringUntil('\n');




      if (text.startsWith("N")) {
        text.replace("N", "");
        normal_speed = text.toDouble();
        
        
        Serial.println(normal_speed);

      } 
    }
  }
}






TaskHandle_t Task1;
void loop3(void* pvParameters) {

  for (;;) {
    long nowmilis = millis();
  }
}
int8_t reps = 1;
uint8_t saturation = 255;
uint8_t brightness = 255;
bool gammify = true;

void rainbow(uint16_t first_hue) {

  for (uint16_t i = 4; i < 19; i++) {
    uint16_t hue = first_hue + (i * reps * 65536) / 11;
    uint32_t color = strip.ColorHSV(hue, saturation, brightness);
    if (gammify) color = strip.gamma32(color);

    strip.setPixelColor(i, color);
  }
}





void loop2(void* pvParameters) {
  uint32_t color = strip.Color(0, 0, 127);
  long interval = 50;
  long previousMillis = millis();
  int b_pos = 0;
  int b_max = 3;
  int max_led = 3;

  double timer;
  long max_range = 5 * 65536;
  long current_position = 0;

  const long interval2 = 10;
  long currentMillis = millis();
  bool red = false;
  uint32_t red_cl = strip.Color(255, 0, 0);

  strip.show();
  delay(1500);
  for (;;) {


    if (digitalRead(button) != is_running) {
      if (is_running == HIGH) {
        is_running = LOW;


      } else {
        is_running = HIGH;
      }
    }

    if (is_running == LOW) {
      long nowmilis = millis();

      if (nowmilis - previousMillis >= interval) {
        previousMillis = nowmilis;


        strip.clear();
        strip.fill(red_cl, 19, 23);
        for (int c = b_pos; c < max_led; c += 3) {
          strip.setPixelColor(c, color);
        }
        strip.show();
        b_pos++;
        if (b_pos > b_max) {
          b_pos = 0;
        }
      }
      if ((nowmilis - currentMillis) >= interval2) {

        currentMillis = nowmilis;
        rainbow(current_position);
        strip.show();
        current_position += 256;
        if (current_position > current_position) {
          current_position = 0;
        }
      }
    } else {
    }
  }
}







void setup() {
  SerialBT.begin("test");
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

  strip.begin();             // INITIALIZE NeoPixel strip object (REQUIRED)
  strip.show();              // Turn OFF all pixels ASAP
  strip.setBrightness(255);  // set emitter pin
  xTaskCreatePinnedToCore(loop2, "Task1", 10000, NULL, 10, &Task1, 1);




  myservo.write(servoR);
  delay(500);
  myservo.write(servoL);
  delay(1000);
  myservo.write(100);
  Serial.begin(9600);
  delay(500);
  Serial.println("starting up");

  digitalWrite(2, HIGH);



  for (uint16_t i = 0; i < 400; i++) {
    delay(1);
    qtr.calibrate();
    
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


  // print the calibration maximum values measured when emitters were on




  myservo.write(100);

  myPID.SetOutputLimits(-255, 255);
  myPID.SetSampleTime(10);
  myPID.SetMode(AUTOMATIC);
  analogWrite(motorpinR, normal_speed);
  analogWrite(motorpinL, normal_speed);
  qtr.setTimeout(3000);
}






void loop() {
  if (is_running == HIGH) {
    Input = qtr.readLineBlack(sensorValues);
    if ((millis() - timer) > 10000) {
      qtr.read(rawvalues);
      if (rawvalues[0] > 1000 && rawvalues[7] > 1000) {
        analogWrite(motorpinR, 0);
        analogWrite(motorpinL, 0);
        delay(10000);
      }
    }


    myPID.Compute();
    analogWrite(motorpinR, constrain(normal_speed - Output, min_speed, max_speed));
    analogWrite(motorpinL, constrain(normal_speed + Output, min_speed, max_speed));

    reversedAngle = map(Output, -255, 255, servoL, servoR);

    myservo.write(reversedAngle);






    Serial.print(Output);
    Serial.print(" ");
    Serial.print(reversedAngle);
    Serial.print(" ");
    Serial.println(Input);
    delay(10);



  } else {
    timer = millis();
    analogWrite(motorpinR, 0);
    analogWrite(motorpinL, 0);
    delay(10);
    for(int posDegrees = 0; posDegrees <= 180; posDegrees++) {
    myservo.write(posDegrees);
    Serial.println(posDegrees);
    delay(20);
    }

    for(int posDegrees = 180; posDegrees >= 0; posDegrees--) {
      myservo.write(posDegrees);
      Serial.println(posDegrees);
      delay(20);
    }

  }
}
