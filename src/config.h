// Define neopixel count
#define NEOPIXEL_COUNT 1

// Added PWM configuration for motors
#define MOTOR_PWM_FREQ 10000
#define MOTOR_PWM_RESOLUTION 10
#define MOTOR_MAX_DUTY_CYCLE ((1 << MOTOR_PWM_RESOLUTION) - 1)

// Define the PID constants
#define PID_MIN -MOTOR_MAX_DUTY_CYCLE
#define PID_MAX MOTOR_MAX_DUTY_CYCLE
float Kp = 0.0155, Ki = 0.000013, Kd = 0.0005;
const uint32_t sampleTimeUs = 10000; // 10ms ! uvazovať zmeniť frekvenciu na 10ms
const uint8_t SensorCount = 16; // number of sensors





// Motor settings
const int baseSpeed = 642; // base speed of the motors ex of 160
const int MinMaxFront[2] = {0, MOTOR_MAX_DUTY_CYCLE}; // min max front speed  max is 1023
const int MinMaxRear[2] = {0, MOTOR_MAX_DUTY_CYCLE};  // min max rear speed  max is 1023
const int frontServorange[2] = {800, 2200};
const int rearServorange[2] = {800, 2200};
const int LINE_SENSOR_MIDPOINT = 7500; //  constant for sensor midpoint
const int MinMaxFrontAngle[2] = {0, 180}; 
const int MinMaxRearAngle[2] = {0, 180}; 



unsigned long straightStartTime = 0;
const unsigned long straightDuration = 500; // 1 second
