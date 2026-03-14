/*! \mainpage Section-4 Experiment-1: Interrupt Switch 
 */

#include "firebird_simulation.h"
#include <avr/interrupt.h>


/**
 * Makes ONLY Buzzer pin as output and makes it LOW initially
 */
void buzzer_pin_config(void) {

	// Make ONLY Buzzer pin as output
	buzzer_ddr_reg |= (1 << buzzer_pin);

	// Turn ONLY the Buzzer pin LOW
	buzzer_port_reg &= ~(1 << buzzer_pin);
}


/**
 * Makes ONLY Interrupt Switch pin as input and pulls it up internally
 */
void interrupt_sw_pin_config(void) {

	// Make ONLY Interrupt Switch pin as input
	interrupt_sw_ddr_reg &= ~(1 << interrupt_sw_pin);

	// Make ONLY Interrupt Switch pin internally pull-up
	interrupt_sw_port_reg |= (1 << interrupt_sw_pin);
}


/**
 * Configures External Interrupt on the Interrupt Switch
 */
void interrupt_sw_config(void) {

	cli();   // Disable interrupts globally
	
	// Enable INT7
	EIMSK_reg |= (1 << interrupt_switch_pin);
	
	// Low level detection on INT7
	EICRB_reg &= ~((1 << interrupt_ISC_switch_bit1) | (1 << interrupt_ISC_switch_bit0));
	
	sei();   // Enable interrupts globally
}


void buzzer_on(void)
{
	buzzer_port_reg |= (1 << buzzer_pin);     // Turn ONLY the buzzer pin HIGH
}

void buzzer_off(void)
{
	buzzer_port_reg &= ~(1 << buzzer_pin);    // Turn ONLY the buzzer pin LOW
}


/**
 * Interrupt Service Routine for INT7
 */
ISR(interrupt_isr_vect) {

	buzzer_on();      // Turn ON buzzer when switch pressed
}


//---------------------------------- MAIN ----------------------------------------------------------------
int main(void) {

	buzzer_pin_config();
	interrupt_sw_pin_config();
	interrupt_sw_config();

	while (1) {
		buzzer_off();   // Keep buzzer OFF until interrupt occurs
	}
}