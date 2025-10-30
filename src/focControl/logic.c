#include "logic.h"

float fastSin(float angle) {
	return 0.0f;
}

float fastCos(float angle) {
	return 0.0f;
}

float constrain(float value, float min, float max) {
	if (value < min) return min;
	if (value > max) return max;
	return value;
}

void clarkTransform(ThreePhase* three_phase, TwoPhase* two_phase) {
	two_phase->alpha = three_phase->a;
	two_phase->beta = (three_phase->a + 2.0f * three_phase->b) / SQRT3;
}

void parkTransform(TwoPhase* two_phase, DQ* dq, float angle) {
	
}

void inverseParkTransform(DQ* dq, TwoPhase* two_phase, float angle) {

}

void svpwm(TwoPhase* two_phase, ThreePhase* duty){

}

void PIControllerUpdate(PI_Controller* pi, float error, float dt) {

}
