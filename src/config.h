// Define neopixel count
#define NEOPIXEL_COUNT 1

// Define the PID constants
#define PID_MIN -255
#define PID_MAX 255
float Kp = 0.015, Ki = 0.000015, Kd = 0.001;
const uint32_t sampleTimeUs = 20000; // 10ms ! uvazovať zmeniť frekvenciu na 10ms
const uint8_t SensorCount = 16; // number of sensors

// Motor settings
const int baseSpeed = 110;            // base speed of the motors
const int MinMaxFront[2] = {25, 150}; // minimum and maximum speed values for the front motors
const int MinMaxRear[2] = {25, 150};  // minimum and maximum speed values for the rear motors
const int rearServorange[2] = {1000, 2000};
const int frontServorange[2] = {1000, 2000};
const int LINE_SENSOR_MIDPOINT = 7500; //  constant for sensor midpoint
const int MinMaxFrontAngle[2] = {0, 180}; 
const int MinMaxRearAngle[2] = {0, 180}; 
