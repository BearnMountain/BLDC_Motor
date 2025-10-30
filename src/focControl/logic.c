#include "logic.h"
#include "util.h"
#include <stdlib.h>

void clarkTransform(MotorPhase* abc, StationaryFrame* ab) {
	ab->alpha = abc->a;
	ab->beta = (abc->a + 2.0f * abc->b) / SQRT3;
} 

void parkTransform(StationaryFrame* ab, RotatingFrame* dq, float angle) {
	float cos_e = fastCos(angle);
	float sin_e = fastSin(angle);

	dq->d = ab->alpha * cos_e + ab->beta * sin_e;
	dq->q = -ab->alpha * sin_e + ab->beta * cos_e;
}

void inverseParkTransform(RotatingFrame* dq, StationaryFrame* ab, float angle) {
	float cos_e = fastCos(angle);
	float sin_e = fastSin(angle);

	ab->alpha = dq->d * cos_e - dq->q * sin_e;
	ab->beta = dq->d * sin_e + dq->q * cos_e;
}

void inverseClarkeTransform(StationaryFrame* ab, MotorPhase* abc, float angle) {
	abc->a = ab->alpha;	
	abc->b = -0.5 * ab->alpha + SQRT3_OVER_2 * ab->beta;	
	abc->c = -0.5 * ab->alpha - SQRT3_OVER_2 * ab->beta;	
}

void svpwm(StationaryFrame* ab, MotorPhase* duty) {
    float alpha = ab->alpha;
    float beta = ab->beta;
    
    // Sector calculation
    float u1 = beta;
    float u2 = -0.5f * beta + SQRT3_OVER_2 * alpha;
    float u3 = -0.5f * beta - SQRT3_OVER_2 * alpha;
    
    // Calculate duty cycles
    float t1, t2, t0;
    uint8_t sector;
    
    if (u1 > 0) sector = (u2 > 0) ? ((u3 > 0) ? 2 : 6) : ((u3 > 0) ? 3 : 1);
    else sector = (u2 > 0) ? ((u3 > 0) ? 4 : 2) : ((u3 > 0) ? 5 : 1);
    
    // Simplified SVPWM - calculate times based on sector
    float u_mag = sqrtf(alpha * alpha + beta * beta);
    float modulation = u_mag / (VOLTAGE_LIMIT / SQRT3);
    modulation = constrain(modulation, 0.0f, 1.0f);
    
    // Simple sinusoidal modulation (can be replaced with full SVPWM)
    duty->a = 0.5f + modulation * fastCos(atan2f(beta, alpha)) * 0.5f;
    duty->b = 0.5f + modulation * fastCos(atan2f(beta, alpha) - 2.0f * PI/3.0f) * 0.5f;
    duty->c = 0.5f + modulation * fastCos(atan2f(beta, alpha) + 2.0f * PI/3.0f) * 0.5f;
}

float PIControllerUpdate(PI_Controller* pi, float error, float dt) {
	// Proportional term
    float p_term = pi->kp * error;
    
    // Integral term with anti-windup
    pi->integrator += pi->ki * error * dt;
    pi->integrator = constrain(pi->integrator, -pi->limit, pi->limit);
    
    // Calculate output
    pi->output = p_term + pi->integrator;
    pi->output = constrain(pi->output, -pi->limit, pi->limit);
    
    return pi->output;
}
