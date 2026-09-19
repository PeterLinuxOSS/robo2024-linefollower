#include <QTRSensors.h>
#include <ESP32Servo.h>

#include <PID_v1.h>  // https://github.com/br3ttb/Arduino-PID-Library
#include "BluetoothSerial.h"
#include <Adafruit_NeoPixel.h>

BluetoothSerial SerialBT;

double servoR = 0;
double servoL = 140;
int motorfreq;
const int motorpinR = 23;
const int motorpinL = 22;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];

const int servoPin = 18;
const int max_speed = 255;
const int min_speed = 0;
const int normal_speed = 220;
double Input, Output, Setpoint;
double Kp = 0.015, Ki = 0, Kd = 0.15;


PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, REVERSE);

const int argb_pin = 17;
// Sensor setup
QTRSensors qtr;

// Servo object
Servo myservo;

bool is_running = HIGH;


Adafruit_NeoPixel strip(11, argb_pin, NEO_GRB + NEO_KHZ800);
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

  for (uint16_t i = 6; i < 11; i++) {
    uint16_t hue = first_hue + (i * reps * 65536) / 11;
    uint32_t color = strip.ColorHSV(hue, saturation, brightness);
    if (gammify) color = strip.gamma32(color);
    
    strip.setPixelColor(i, color);
  }
}

/*
void loop2(void* pvParameters) {
  uint32_t color = strip.Color(0, 0, 127);
  long interval = 50;
  long previousMillis = millis();
  int b_pos = 0;
  int b_max = 3;
  int max_led = 5;

  long max_range = 5 * 65536;
  long current_position = 0;

  const long interval2 = 10;
  long currentMillis = millis();

  for (;;) {
    long nowmilis = millis();

    if (nowmilis - previousMillis >= interval) {
      previousMillis = nowmilis;


      strip.clear();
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
  }
}*/





void loop2(void* pvParameters) {
  for (;;) {

    if (SerialBT.available()) {
      String text = SerialBT.readString();
      if (text.startsWith("P")) {
        text.replace("P", "");
        Kp = text.toDouble();
        myPID.SetTunings(Kp, Ki, Kd);
        SerialBT.print("Kp set to: ");
        SerialBT.println(Kp);

      } else if (text.startsWith("D")) {
        text.replace("D", "");
        Kd = text.toDouble();
        myPID.SetTunings(Kp, Ki, Kd);
        SerialBT.print("Kd set to: ");
        SerialBT.println(Kd);

      } else if (text.startsWith("I")) {
        text.replace("I", "");
        Ki = text.toDouble();
        myPID.SetTunings(Kp, Ki, Kd);
        SerialBT.print("Ki set to: ");
        SerialBT.println(Ki);

      } else if (text.startsWith("R")) {
        SerialBT.print("Kp: ");
        SerialBT.print(Kp);
        SerialBT.print(" Ki: ");
        SerialBT.print(Ki);
        SerialBT.print(" Kd: ");
        SerialBT.println(Kd);
      } else if (text.startsWith("pause")) {
        SerialBT.print("Is running: ");
        SerialBT.println(!is_running);
        if (is_running == true) {
          myPID.SetMode(MANUAL);
          analogWrite(motorpinR, 0);
          analogWrite(motorpinL, 0);

        } else {
          myPID.SetMode(AUTOMATIC);
        }
        is_running = !is_running;
      }
    }
  }
}






void setup() {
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
  strip.setBrightness(100);  // set emitter pin
  SerialBT.begin("ESP32test");
  xTaskCreatePinnedToCore(loop2, "Task1", 10000, NULL, 1, &Task1, 1);
  
  qtr.setTimeout(3000);

  Serial.println();
  Serial.println();

  myservo.write(servoR);
  delay(1000);
  myservo.write(servoL);
  delay(1000);
  
  Serial.begin(9600);
  delay(500);
  Serial.println("starting up");

  digitalWrite(2, HIGH);



  for (uint16_t i = 0; i < 400; i++) {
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


  myservo.write(100);

  myPID.SetOutputLimits(servoR, servoL);
  myPID.SetSampleTime(0);
  myPID.SetMode(AUTOMATIC);
  analogWrite(motorpinR, normal_speed);
  analogWrite(motorpinL, normal_speed);
}






void loop() {
  Input = qtr.readLineBlack(sensorValues);


  myPID.Compute();
  myservo.write(Output);
  Serial.println(Input);
  motorfreq = map(Output, servoR, servoL, -max_speed, max_speed);
  
    analogWrite(motorpinL, constrain(normal_speed - motorfreq, min_speed, max_speed));
    analogWrite(motorpinR, constrain(normal_speed + motorfreq, min_speed, max_speed));

  
  delay(10);
}
