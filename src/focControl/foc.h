#ifndef __FOC_H_
#define __FOC_H_

#include "logic.h"

typedef struct {
    float electrical_angle;   // Current rotor angle (electrical)
    float mechanical_angle;   // Mechanical angle from encoder
    float velocity;           // Angular velocity
    MotorPhase currents;      // Measured phase currents
    RotatingFrame current_dq; // DQ frame currents
    RotatingFrame voltage_dq; // DQ frame voltages
    MotorPhase duty_cycles;   // PWM duty cycles
} FOC_State;

void FOC_Init(void);
void FOC_UpdateAngle(float encoder_angle);
void FOC_Loop(float target_q, float target_d, MotorPhase* measured_current);
void FOC_VelocityControl(float target_velocity);
void FOC_ControlTask(void);

#endif
