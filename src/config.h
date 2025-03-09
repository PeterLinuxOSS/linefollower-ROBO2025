// Define neopixel count
#define NEOPIXEL_COUNT 20

// Define the PID constants
#define PID_MIN -255
#define PID_MAX 255
#define MAX_SPEED 200
float Kp = 0.0155, Ki = 0.000013, Kd = 0.0005;
const uint32_t sampleTimeUs = 5000; // 10ms ! uvazovať zmeniť frekvenciu na 10ms
const uint8_t SensorCount = 16; // number of sensors

// Motor settings
const int baseSpeed = 160;            // base speed of the motors
const int MinMaxFront[2] = {0, MAX_SPEED}; // minimum and maximum speed values for the front motors
const int MinMaxRear[2] = {0, MAX_SPEED};  // minimum and maximum speed values for the rear motors
const int frontServorange[2] = {700, 2100};
const int rearServorange[2] = {1000, 2000};
const int LINE_SENSOR_MIDPOINT = 7500; //  constant for sensor midpoint
const int MinMaxFrontAngle[2] = {0, 180}; 
const int MinMaxRearAngle[2] = {0, 180}; 

unsigned long straightStartTime = 0;
const unsigned long straightDuration = 500; // 0.5S
