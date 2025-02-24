#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <ESP32Servo.h>
#include <TimerOne.h>
#include <QuickPID.h>
#include <QTRSensors.h>
#include "pins.h"

Servo front_servo;
Servo rear_servo;

// PID settings
volatile bool computeNow = false;
const uint32_t sampleTimeUs = 10000; // 100ms
float Setpoint, Input, Output;
float Kp = 0.07, Ki = 0, Kd = 0;

// Motor settings
const int baseSpeed = 100;            // base speed of the motors
const int MinMaxFront[2] = {20, 255}; // minimum and maximum speed values for the front motors
const int MinMaxRear[2] = {20, 255};  // minimum and maximum speed values for the rear motors
const int rearServorange[2] = {960, 1960};
const int frontServorange[2] = {1000, 2000};
const int LINE_SENSOR_MIDPOINT = 7500; //  constant for sensor midpoint
QuickPID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, QuickPID::pMode::pOnError, QuickPID::dMode::dOnMeas, QuickPID::iAwMode::iAwCondition, QuickPID::Action::direct);
Adafruit_NeoPixel pixels(1, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

QTRSensors qtr;
const uint8_t SensorCount = 16;
uint16_t sensorValues[SensorCount];

void runPid()
{
  computeNow = true;
}

void set_color(uint8_t r, uint8_t g, uint8_t b)
{
  pixels.setPixelColor(0, pixels.Color(r, g, b));
  pixels.show();
}

void set_color_by_position(uint16_t position)
{
  int deviation = (int)position - LINE_SENSOR_MIDPOINT;
  uint8_t red = 0, green = 0, blue = 0;
  if (deviation < 0)
  { // left side: increase red intensity
    red = map(abs(deviation), 0, LINE_SENSOR_MIDPOINT, 0, 255);
    green = 255 - red;
  }
  else if (deviation > 0)
  { // right side: increase blue intensity
    blue = map(deviation, 0, LINE_SENSOR_MIDPOINT, 0, 255);
    green = 255 - blue;
  }
  else
  { // centered
    green = 255;
  }
  set_color(red, green, blue);
}

void init_steering()
{
  front_servo.setPeriodHertz(50);
  rear_servo.setPeriodHertz(50);
  front_servo.attach(SERVO_FRONT, frontServorange[0], frontServorange[1]);
  rear_servo.attach(SERVO_REAR, rearServorange[0], rearServorange[1]);
  rear_servo.write(180);
  front_servo.write(180);
  delay(1000);
  rear_servo.write(0);
  front_servo.write(0);
  delay(1000);
  rear_servo.write(90);
  front_servo.write(90);
}

void init_PID()
{
  static int pid_state = 0;
  switch (pid_state)
  {
  case 0:
    Setpoint = LINE_SENSOR_MIDPOINT;
    Input = LINE_SENSOR_MIDPOINT;
    myPID.SetOutputLimits(-255, 255);
    myPID.SetMode(QuickPID::Control::automatic);
    pid_state = 1;
    return;
  case 1:

    Timer1.initialize(sampleTimeUs);
    Timer1.attachInterrupt(runPid);
    pid_state = 0;
    set_color(0, 255, 255);
    return;
  }
}

void init_qtr()
{
  qtr.setTypeRC();

  qtr.setSensorPins(SENSOR_PINS, SensorCount);
  qtr.setEmitterPins(EMITTER_ODD, EMITTER_EVEN);

  bool calibrationSuccess = true;
  for (uint16_t i = 0; i < 300; i++)
  {
    qtr.calibrate();
  }
  for (uint8_t i = 0; i < SensorCount; i++)
  {
    int cal_result = qtr.calibrationOn.maximum[i] - qtr.calibrationOn.minimum[i];
    if (cal_result < 300)
    {
      calibrationSuccess = false;
      break;
    }
  }

  if (calibrationSuccess)
  {
    for (int i = 0; i < 3; i++) // flash green light 3 times
    {
      set_color(0, 255, 0);
      delay(250);
      set_color(0, 0, 0);
      delay(250);
    }
  }
  else
  {
    while (true)  // flash red light pernamently calibration failed
    {
      set_color(255, 0, 0);
      delay(500);
      set_color(0, 0, 0);
      delay(500);
    }
  }
}

void init_motors()
{
  pinMode(MOTOR_FRONT_L, OUTPUT);
  pinMode(MOTOR_FRONT_R, OUTPUT);
  pinMode(MOTOR_REAR_L, OUTPUT);
  pinMode(MOTOR_REAR_R, OUTPUT);

  analogWrite(MOTOR_FRONT_L, 0);
  analogWrite(MOTOR_FRONT_R, 0);
  analogWrite(MOTOR_REAR_L, 0);
  analogWrite(MOTOR_REAR_R, 0);
}

void test_motors()
{
  Serial.println("Testing motors");
  
  for (int i = 0; i < 255; i++)
  {
    set_color(i, 0, i);
    analogWrite(MOTOR_FRONT_L, i);
    analogWrite(MOTOR_FRONT_R, i);
    analogWrite(MOTOR_REAR_L, i);
    analogWrite(MOTOR_REAR_R, i);
    delay(100);
  }
  while (true)
  {
    set_color(0, 0, 0);
    delay(500);
    set_color(255, 0, 255);
    delay(500);
  }
}

void test_servos()
{
  Serial.println("Testing servos");
  while (true)
  {
    set_color(255, 0, 140);
    for (int i = 0; i < 180; i++)
    {
      front_servo.write(i);
      rear_servo.write(i);
      delay(10);
    }
    set_color(0, 0, 0);
    for (int i = 180; i > 0; i--)
    {
      front_servo.write(i);
      rear_servo.write(i);
      delay(10);
    }
  }
}

void test_sensor()
{
  Serial.println("Testing sensor");
  while (true)
  {
    Input = qtr.readLineBlack(sensorValues);
    Serial.println(Input);
    set_color_by_position(Input);
    delay(100);
  }
}

void setup()
{
  Serial.begin(9600);
  set_color(255, 0, 0);
  init_motors();
  
  

#ifdef TEST_MOTOR
  test_motors();
#elif TEST_SERVO
  init_steering();
  test_servos();
#elif TEST_SENSOR
  init_qtr();
  test_sensor();
#endif
  init_steering();
  
  
 
  delay(1000);
  set_color(255, 255, 0);
  init_qtr();
  Serial.println("Setup complete");
  
  init_PID();
  
  init_PID();
}

void loop()
{
  if (computeNow)
  {
    Input = qtr.readLineBlack(sensorValues);
    myPID.Compute();

#ifdef DEBUG
    Serial.print("Input: ");
    Serial.print(Input);
    Serial.print(" Output: ");
    Serial.print(Output);
#endif

    int frontOutput = map(Output, -255, 255, frontServorange[0], frontServorange[1]);
    int rearOutput = map(Output, -255, 255, rearServorange[0], rearServorange[1]);  // fixed mapping bug
    int motorOutput = map(Output, -255, 255, 0, 255);

#ifndef WITHOUT_SERVO
    front_servo.writeMicroseconds(frontServorange[1] - frontOutput);
    rear_servo.writeMicroseconds(rearOutput);
#endif

    float diff_front = motorOutput * 0.5;
    float diff_rear = motorOutput;

    int frontLeftSpeed = constrain((int)(baseSpeed + diff_front), MinMaxFront[0], MinMaxFront[1]);
    int frontRightSpeed = constrain((int)(baseSpeed - diff_front), MinMaxFront[0], MinMaxFront[1]);
    int rearLeftSpeed = constrain((int)(baseSpeed + diff_rear), MinMaxRear[0], MinMaxRear[1]);
    int rearRightSpeed = constrain((int)(baseSpeed - diff_rear), MinMaxRear[0], MinMaxRear[1]);

#ifndef WITHOUT_MOTOR
    analogWrite(MOTOR_FRONT_L, frontLeftSpeed);
    analogWrite(MOTOR_FRONT_R, frontRightSpeed);
    analogWrite(MOTOR_REAR_L, rearLeftSpeed);
    analogWrite(MOTOR_REAR_R, rearRightSpeed);
#endif

    computeNow = false;
  }
}
