#ifndef __LOGIC_H_
#define __LOGIC_H_

#include <math.h>


// ======== CONFIG ========
#define PWM_FREQUENCY     0
#define CONTROL_FREQUENCY 0
#define PWM_MAX           0
#define VOLTAGE_LIIT      0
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
} TwoPhase;

typedef struct { 
    float a;
    float b;
    float c;
} ThreePhase;

typedef struct { 
	float d;
	float q;
} DQ;

typedef struct {
    float kp;
    float ki;
    float integrator;
    float output;
    float limit;
} PI_Controller;

typedef struct {
    float electrical_angle;   // Current rotor angle (electrical)
    float mechanical_angle;   // Mechanical angle from encoder
    float velocity;           // Angular velocity
    ThreePhase currents;         // Measured phase currents
    DQ current_dq;          // DQ frame currents
    DQ voltage_dq;          // DQ frame voltages
    ThreePhase duty_cycles;      // PWM duty cycles
} FOC_State;

FOC_State foc_state = {0};

// ======== UTIL ========
float fastSin(float angle);
float fastCos(float angle);
float constrain(float value, float min, float max);

// ======== CLARKE TRANSFORM ========
void clarkTransform(ThreePhase* three_phase, TwoPhase* two_phase); // 3 phase -> 2 phase orthogonal vectors

// ======== PARK TRANSFORM ========
void parkTransform(TwoPhase* two_phase, DQ* dq, float angle); // stationary frame -> rotating frame

// ======== INVERSE PARK TRANSFORM ========
void inverseParkTransform(DQ* dq, TwoPhase* two_phase, float angle);

// ======== SPACE VECTOR MODULATION ========
void svpwm(TwoPhase* two_phase, ThreePhase* duty); // converts alpha-beta voltages to 3-phase pwm duty cycle
//
// ======== PROPORTIONAL INTEGRAL CONTROLLER ========
void PIControllerUpdate(PI_Controller* pi, float error, float dt);

#endif
