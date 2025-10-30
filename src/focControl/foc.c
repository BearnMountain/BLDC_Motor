#include "foc.h"

static FOC_State foc_state = {0};
static PI_Controller PI_d, PI_q, PI_velocity;

void FOC_Init(void) {
	PI_d.kp =         KP_CURRENT;
	PI_d.ki =         KP_CURRENT;
	PI_d.integrator = 0.0f;
	PI_d.output =     0.0f;
	PI_d.limit =      VOLTAGE_LIMIT;
	 
	PI_q.kp =         KP_CURRENT;
	PI_q.ki =         KP_CURRENT;
	PI_q.integrator = 0.0f;
	PI_q.output =     0.0f;
	PI_q.limit =      VOLTAGE_LIMIT;

	PI_velocity.kp =         KP_VELOCITY;
	PI_velocity.ki =         KP_VELOCITY;
	PI_velocity.integrator = 0.0f;
	PI_velocity.output =     0.0f;
	PI_velocity.limit =      CURRENT_LIMIT;
	
	foc_state.electrical_angle = 0.0f;
	foc_state.mechanical_angle = 0.0f;
	foc_state.velocity = 0.0f;
}
void FOC_UpdateAngle(float encoder_angle) {
	static float prev_angle = 0.0f;
	static float dt = 1.0f/CONTROL_FREQUENCY;

	foc_state.mechanical_angle = encoder_angle;
	foc_state.electrical_angle = encoder_angle * POLE_PAIRS;
}
void FOC_Loop(float target_q, float target_d, MotorPhase* measured_current) {

}
void FOC_VelocityControl(float target_velocity) {

}
void FOC_ControlTask(void) {

}
