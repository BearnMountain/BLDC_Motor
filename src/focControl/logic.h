#ifndef __LOGIC_H_
#define __LOGIC_H_

#include <math.h>


// ======== CONFIG ========
#define PWM_FREQUENCY     0
#define CONTROL_FREQUENCY 0
#define PWM_MAX           0
#define VOLTAGE_LIMIT     0
#define CURRENT_LIMIT     0
#define POLE_PAIRS        0

// needs tuning for motor
#define KP_CURRENT  0.1f
#define KI_CURRENT  0.1f 
#define KP_VELOCITY 0.1f 
#define KI_VELOCITY 0.1f


// math constants
#define SQRT3        1.732050808f
#define SQRT3_OVER_2 0.866025404f
#define PI           3.14159265359f

// ======== DATA STRUCTS ========
typedef struct { // 2D orthogonal vectors, converts phase3d to them
	float alpha;
	float beta;
} StationaryFrame;

typedef struct { 
    float a;
    float b;
    float c;
} MotorPhase;

typedef struct { 
	float d; // flux axis
	float q; // torque axis
} RotatingFrame;

typedef struct {
    float kp;
    float ki;
    float integrator;
    float output;
    float limit;
} PI_Controller;

void clarkTransform(MotorPhase* abc, StationaryFrame* ab); // 3 phase -> 2 phase orthogonal vectors
void parkTransform(StationaryFrame* ab, RotatingFrame* dq, float angle); // stationary frame -> rotating frame
void inverseParkTransform(RotatingFrame* dq, StationaryFrame* ab, float angle);
void inverseClarkeTransform(StationaryFrame* ab, MotorPhase* abc, float angle);
void svpwm(StationaryFrame* ab, MotorPhase* duty); // converts alpha-beta voltages to 3-phase pwm duty cycle
float PIControllerUpdate(PI_Controller* pi, float error, float dt);

#endif
