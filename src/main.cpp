#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <ESP32Servo.h>
#include <TimerOne.h>
#include <QuickPID.h>
#include <QTRSensors.h>
#include "pins.h"
#include "config.h"
#include <math.h> // added for fabs
#include <numeric>

// Init Servos
Servo front_servo;
Servo rear_servo;
// Init PID controller
volatile bool computeNow = false;
float Setpoint, Input, Output;
unsigned long started;
QuickPID myPID(
    &Input,
    &Output,
    &Setpoint,
    Kp,
    Ki,
    Kd,
    QuickPID::pMode::pOnError,
    QuickPID::dMode::dOnMeas,
    QuickPID::iAwMode::iAwCondition,
    QuickPID::Action::direct);

int frontOutput, rearOutput, motorOutput;
int frontLeftSpeed, frontRightSpeed, rearLeftSpeed, rearRightSpeed;

// Init NeoPixel
Adafruit_NeoPixel pixels(NEOPIXEL_COUNT, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// Init QTR Sensor
QTRSensors qtr;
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
    myPID.SetOutputLimits(PID_MIN, PID_MAX);
    myPID.SetSampleTimeUs(sampleTimeUs);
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
    for (uint8_t i = 0; i < SensorCount; i++)
    {
      Serial.print(qtr.calibrationOn.minimum[i]);
      Serial.print(' ');
    }
    Serial.println();

    // print the calibration maximum values measured when emitters were on
    for (uint8_t i = 0; i < SensorCount; i++)
    {
      Serial.print(qtr.calibrationOn.maximum[i]);
      Serial.print(' ');
    }
    Serial.println();
    Serial.println();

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
    while (true) // flash red light pernamently calibration failed
    {
      set_color(255, 0, 0);
      delay(500);
      set_color(0, 0, 0);
      delay(500);
    }
  }
}

// Modify init_motors to attach PWM channels instead of using analogWrite
void init_motors()
{
  // Set up PWM channels for each motor
  ESP32PWM::attachPin(MOTOR_FRONT_L, MOTOR_FRONT_L_CH, MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);
  ESP32PWM::attachPin(MOTOR_FRONT_R, MOTOR_FRONT_R_CH, MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);
  ESP32PWM::attachPin(MOTOR_REAR_L,  MOTOR_REAR_L_CH,  MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);
  ESP32PWM::attachPin(MOTOR_REAR_R,  MOTOR_REAR_R_CH,  MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);
  
  // Initialize motors to 0 speed
  ESP32PWM::setDuty(MOTOR_FRONT_L_CH, 0);
  ESP32PWM::setDuty(MOTOR_FRONT_R_CH, 0);
  ESP32PWM::setDuty(MOTOR_REAR_L_CH,  0);
  ESP32PWM::setDuty(MOTOR_REAR_R_CH,  0);
}

// Modify test_motors to use ESP32PWM duty setting
void test_motors()
{
  Serial.println("Testing motors");
  for (int i = 0; i < 255; i++)
  {
    set_color(i, 0, i);
    ESP32PWM::setDuty(MOTOR_FRONT_L_CH, i);
    ESP32PWM::setDuty(MOTOR_FRONT_R_CH, i);
    ESP32PWM::setDuty(MOTOR_REAR_L_CH, i);
    ESP32PWM::setDuty(MOTOR_REAR_R_CH, i);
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
    for (int i = rearServorange[0]; i <= rearServorange[1]; i += 10) // Adjust the range and step as needed
    {
      front_servo.writeMicroseconds(i);
      rear_servo.writeMicroseconds(i);
      delay(10);
    }
    set_color(0, 0, 0);
    for (int i = rearServorange[0]; i >= rearServorange[1]; i -= 10) // Adjust the range and step as needed
    {
      front_servo.writeMicroseconds(i);
      rear_servo.writeMicroseconds(i);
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
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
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
  started = millis();
}

bool isFinishLineDetected(const uint16_t *values, size_t count, uint16_t threshold)
{
    // Count the number of sensors detecting the line
    size_t lineSensorCount = 0;
    for (size_t i = 0; i < count; ++i)
    {
        if (values[i] > threshold)
        {
            lineSensorCount++;
        }
    }
    // Consider the finish line detected if more than half the sensors detect it
    return lineSensorCount > (count / 2);
}

// In loop, replace analogWrite with ESP32PWM::setDuty
void loop()
{
  if (computeNow)
  {
    Input = qtr.readLineBlack(sensorValues);
    myPID.Compute();
    if (started + 5000 < millis())
    {
      if (isFinishLineDetected(sensorValues, SensorCount, 200))
      {
        ESP32PWM::setDuty(MOTOR_FRONT_L_CH, 0);
        ESP32PWM::setDuty(MOTOR_FRONT_R_CH, 0);
        ESP32PWM::setDuty(MOTOR_REAR_L_CH, 0);
        ESP32PWM::setDuty(MOTOR_REAR_R_CH, 0);
        rear_servo.writeMicroseconds(1500);
        front_servo.writeMicroseconds(1500);
        for (int i = 0; i < 3; i++) 
        {
          set_color(0, 0, 255);
          delay(500);
          set_color(0, 0, 0);
          delay(500);
        }
      }
    }

    frontOutput = map(Output, PID_MIN, PID_MAX, frontServorange[0], frontServorange[1]);
    rearOutput = map(Output, PID_MIN, PID_MAX, rearServorange[1], rearServorange[0]);

#ifndef WITHOUT_SERVO
    rear_servo.writeMicroseconds(rearOutput);
    front_servo.writeMicroseconds(frontOutput);
#endif

    if (fabs(Output) < 13)
    {
      if (straightStartTime == 0)
      {
        straightStartTime = millis();
      }
      else if (millis() - straightStartTime >= straightDuration)
      {
        frontLeftSpeed = 255;
        frontRightSpeed = 255;
        rearLeftSpeed = 255;
        rearRightSpeed = 255;
      }
    }
    else
    {
      straightStartTime = 0;
      frontLeftSpeed = constrain((int)(baseSpeed + Output), MinMaxFront[0], MinMaxFront[1]);
      frontRightSpeed = constrain((int)(baseSpeed - Output), MinMaxFront[0], MinMaxFront[1]);
      rearLeftSpeed = constrain((int)(baseSpeed + Output), MinMaxRear[0], MinMaxRear[1]);
      rearRightSpeed = constrain((int)(baseSpeed - Output), MinMaxRear[0], MinMaxRear[1]);
    }

#ifndef WITHOUT_MOTOR
    ESP32PWM::setDuty(MOTOR_FRONT_L_CH, frontLeftSpeed);
    ESP32PWM::setDuty(MOTOR_FRONT_R_CH, frontRightSpeed);
    ESP32PWM::setDuty(MOTOR_REAR_L_CH,  rearLeftSpeed);
    ESP32PWM::setDuty(MOTOR_REAR_R_CH,  rearRightSpeed);
#endif

    computeNow = false;
  }
}