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

// Initialize Servos
Servo front_servo;
Servo rear_servo;

// Initialize PID controller
volatile bool computeNow = false;
float Setpoint, Input, Output;
unsigned long started, nowtime;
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
int adjustedSpeed = 0;

// Initialize NeoPixel
Adafruit_NeoPixel pixels(NEOPIXEL_COUNT, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// Initialize QTR Sensor
QTRSensors qtr;
uint16_t sensorValues[SensorCount];

// Function to set the computeNow flag
void runPid()
{
  computeNow = true;
}

// Function to set the color of the NeoPixel
void set_color(uint8_t r, uint8_t g, uint8_t b, std::initializer_list<uint16_t> positions = {0})
{
  for (auto pos : positions)
  {
    pixels.setPixelColor(pos, pixels.Color(r, g, b));
  }
  pixels.show();
}

#ifdef DEBUG
// Function to set the color of the NeoPixel based on the position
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
#endif

// Function to initialize the steering servos
void init_steering()
{
  front_servo.setPeriodHertz(50);
  rear_servo.setPeriodHertz(50);
  front_servo.attach(SERVO_FRONT, frontServorange[0], frontServorange[1]);
  rear_servo.attach(SERVO_REAR, rearServorange[0], rearServorange[1]);

  rear_servo.write(90);
  front_servo.write(90);
}

// Function to initialize the PID controller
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

// Function to initialize the QTR sensor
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
    while (true) // flash red light permanently if calibration failed
    {
      set_color(255, 0, 0);
      delay(500);
      set_color(0, 0, 0);
      delay(500);
    }
  }
}

// Function to initialize the motors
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

#ifdef TEST_MOTOR
// Function to test the motors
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
#endif

#ifdef TEST_SERVO
// Function to test the servos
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
#endif

#ifdef TEST_SENSOR
// Function to test the sensor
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
#endif

// Function to reset the timer
void reset_timer()
{
  started = millis();
  adjustedSpeed = 50;
}

void setup_led(){
  set_color(255,255,255, {1, 2, 3, 4, 5, 6, 7, 8, 9});
  set_color(246,238,3,{10,11});

}

// Setup function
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
  reset_timer();
  setup_led();

}

// Function to detect the finish line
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


void rainbow(int wait) {
  // Hue of first pixel runs 3 complete loops through the color wheel.
  // Color wheel has a range of 65536 but it's OK if we roll over, so
  // just count from 0 to 3*65536. Adding 256 to firstPixelHue each time
  // means we'll make 3*65536/256 = 768 passes through this outer loop:
  for(long firstPixelHue = 0; firstPixelHue < 3*65536; firstPixelHue += 256) {
    for(int i=13; i<pixels.numPixels(); i++) { // For each pixel in strip...
      // Offset pixel hue by an amount to make one full revolution of the
      // color wheel (range of 65536) along the length of the strip
      // (strip.numPixels() steps):
      int pixelHue = firstPixelHue + (i * 65536L / pixels.numPixels());
      // strip.ColorHSV() can take 1 or 3 arguments: a hue (0 to 65535) or
      // optionally add saturation and value (brightness) (each 0 to 255).
      // Here we're using just the single-argument hue variant. The result
      // is passed through strip.gamma32() to provide 'truer' colors
      // before assigning to each pixel:
      pixels.setPixelColor(i, pixels.gamma32(pixels.ColorHSV(pixelHue)));
    }
    pixels.show(); // Update strip with new contents
    delay(wait);  // Pause for a moment
  }
}


// Main loop function
void loop()
{
#ifdef MAIN
  if (computeNow)
  {

    nowtime = millis();
    Input = constrain(qtr.readLineBlack(sensorValues), 0, 15000);
    myPID.Compute();
    if (started + 2000 > nowtime)
    {
      if (adjustedSpeed < 100){
        adjustedSpeed += 1;
      }
      
    }
    else if (started + 5000 < millis())
    {
      adjustedSpeed = baseSpeed;
      if (isFinishLineDetected(sensorValues, SensorCount, 200))
      {
        analogWrite(MOTOR_FRONT_L, 0);
        analogWrite(MOTOR_FRONT_R, 0);
        analogWrite(MOTOR_REAR_L, 0);
        analogWrite(MOTOR_REAR_R, 0);
        rear_servo.writeMicroseconds(1500);
        front_servo.writeMicroseconds(1500);
        for (int i = 0; i < 10; i++)
        {
          set_color(0, 0, 255);
          delay(500);
          set_color(0, 0, 0);
          delay(500);
        }
        reset_timer();
      }
    
    }else{
      adjustedSpeed = baseSpeed;
    }

    frontOutput = map(Output, PID_MIN, PID_MAX, frontServorange[0], frontServorange[1]);
    rearOutput = map(Output, PID_MIN, PID_MAX, rearServorange[1], rearServorange[0]);

#ifndef WITHOUT_SERVO

    rear_servo.writeMicroseconds(rearOutput);
    front_servo.writeMicroseconds(frontOutput);
#endif
#ifdef FAST_SPEED
    if (fabs(Output) < 13 && started + 2000 < nowtime)
    {
      if (straightStartTime == 0)
      {
        straightStartTime = nowtime;
      }
      else if (nowtime - straightStartTime >= straightDuration)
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

      frontLeftSpeed = constrain((int)(adjustedSpeed + Output), MinMaxFront[0], MinMaxFront[1]);
      frontRightSpeed = constrain((int)(adjustedSpeed - Output), MinMaxFront[0], MinMaxFront[1]);
      rearLeftSpeed = constrain((int)(adjustedSpeed + Output), MinMaxRear[0], MinMaxRear[1]);
      rearRightSpeed = constrain((int)(adjustedSpeed - Output), MinMaxRear[0], MinMaxRear[1]);
    }
#else
    
    frontLeftSpeed = constrain((int)(adjustedSpeed + Output), MinMaxFront[0], MinMaxFront[1]);
    frontRightSpeed = constrain((int)(adjustedSpeed - Output), MinMaxFront[0], MinMaxFront[1]);
    rearLeftSpeed = constrain((int)(adjustedSpeed + Output), MinMaxRear[0], MinMaxRear[1]);
    rearRightSpeed = constrain((int)(adjustedSpeed - Output), MinMaxRear[0], MinMaxRear[1]);
#endif

#ifndef WITHOUT_MOTOR
    analogWrite(MOTOR_FRONT_L, frontLeftSpeed);
    analogWrite(MOTOR_FRONT_R, frontRightSpeed);
    analogWrite(MOTOR_REAR_L, rearLeftSpeed);
    analogWrite(MOTOR_REAR_R, rearRightSpeed);
#endif

    computeNow = false;
  }
#else if DESIGN
  rainbow(100);
#endif
  
}