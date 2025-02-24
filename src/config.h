// Define neopixel count
#define NEOPIXEL_COUNT 1

// Define the PID constants
#define PID_MIN -255
#define PID_MAX 255
float Kp = 0.07, Ki = 0, Kd = 0;
const uint32_t sampleTimeUs = 10000; // 100ms
const uint8_t SensorCount = 16; // number of sensors

// Motor settings
const int baseSpeed = 100;            // base speed of the motors
const int MinMaxFront[2] = {20, 255}; // minimum and maximum speed values for the front motors
const int MinMaxRear[2] = {20, 255};  // minimum and maximum speed values for the rear motors
const int rearServorange[2] = {960, 1960};
const int frontServorange[2] = {1000, 2000};
const int LINE_SENSOR_MIDPOINT = 7500; //  constant for sensor midpoint