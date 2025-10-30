#include "stm32g4xx_hal.h"
#include "focControl/logic.h"

void focControlTasks(void);

PI_Controller pi_id, pi_iq, pi_velocity;

int main(void) {

	while (1) {
		// handle some tasks
	}

}

void TIM_IRQHandler(void) {
	focControlTasks(); // every tick, check FOC for motor updates
}

void focControlTasks(void) {
	// 1. read encoder
	// 2. read phase current
	// 3. velocity control
	// 4. FOC Loop
}
