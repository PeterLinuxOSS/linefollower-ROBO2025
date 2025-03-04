// Define neopixel count
#define NEOPIXEL_COUNT 1

// Define the PID constants
#define PID_MIN -255
#define PID_MAX 255
float Kp = 0.0155, Ki = 0.000013, Kd = 0.0005;
const uint32_t sampleTimeUs = 10000; // 10ms ! uvazovať zmeniť frekvenciu na 10ms
const uint8_t SensorCount = 16; // number of sensors

// Motor settings
const int baseSpeed = 160;            // base speed of the motors
const int MinMaxFront[2] = {0, 255}; // minimum and maximum speed values for the front motors
const int MinMaxRear[2] = {0, 255};  // minimum and maximum speed values for the rear motors
const int frontServorange[2] = {800, 2200};
const int rearServorange[2] = {800, 2200};
const int LINE_SENSOR_MIDPOINT = 7500; //  constant for sensor midpoint
const int MinMaxFrontAngle[2] = {0, 180}; 
const int MinMaxRearAngle[2] = {0, 180}; 

// Added PWM configuration for motors
#define MOTOR_PWM_FREQ 5000
#define MOTOR_PWM_RESOLUTION 8
#define MOTOR_FRONT_L_CH 0
#define MOTOR_FRONT_R_CH 1
#define MOTOR_REAR_L_CH 2
#define MOTOR_REAR_R_CH 3

unsigned long straightStartTime = 0;
const unsigned long straightDuration = 500; // 1 second
