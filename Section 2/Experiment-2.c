/*! \mainpage Section-2 Experiment-2: Bar-graph LEDs and Interrupt Switch Interfacing
 *
 * @author     e-Yantra Team
 * @date       2020/02/12
 *
 * \subsection Aim
 * To toggle the status of 2 Bar-graph LEDs depending on whether the Interrupt Switch is pressed or released.
 *
 * \subsection Connections
 * Interrupt Switch				:  PE7 				<br>
 * Bar-graph LED 2				:  PJ1 				<br>
 * Bar-graph LED 6				:  PJ5 				<br>
 * Bar-graph LED 8				:  PJ7 				<br>
 *
 */


//---------------------------------- HEADER FILES -----------------------------------------------------
#include "firebird_simulation.h"
#include <util/delay.h>
#include <stdbool.h>

//---------------------------------- FUNCTIONS ----------------------------------------------------------

/**
 * @brief Makes ONLY 2nd, 6th and 8th Bar-graph LED pins as output and initially sets ONLY 2nd Bar-graph LED as high
 */
void bar_graph_led_pins_config(void) {

	// Make ONLY 2nd, 6th and 8th Bar-graph LED pins as output
	bar_graph_led_ddr_reg |= (1 << bar_graph_led_2_pin) |
							 (1 << bar_graph_led_6_pin) |
							 (1 << bar_graph_led_8_pin);

	// Set ONLY 2nd Bar-graph LED as high
	bar_graph_led_port_reg |= (1 << bar_graph_led_2_pin);
}


/**
 * @brief Makes ONLY Interrupt Switch pin as input and pulls it up internally
 */
void interrupt_sw_pin_config(void) {

	// Make ONLY Interrupt Switch pin as input
	interrupt_sw_ddr_reg &= ~(1 << interrupt_sw_pin);

	// Enable internal pull-up
	interrupt_sw_port_reg |= (1 << interrupt_sw_pin);
}


/**
 * @brief Checks if Interrupt Switch is pressed or not
 */
bool interrupt_switch_pressed(void)
{
	if (!(interrupt_sw_pin_reg & (1 << interrupt_sw_pin)))
	{
		return true;
	}
	else
	{
		return false;
	}
}


/**
 * @brief Sets ONLY a particular Bar-graph LED pin as high
 */
void turn_on_bar_graph_led(unsigned char led_pin) {

	bar_graph_led_port_reg |= (1 << led_pin);
}


/**
 * @brief Sets ONLY a particular Bar-graph LED pin as low
 */
void turn_off_bar_graph_led(unsigned char led_pin) {

	bar_graph_led_port_reg &= ~(1 << led_pin);
}


//---------------------------------- MAIN ----------------------------------------------------------------
int main(void) {

	bar_graph_led_pins_config();
	interrupt_sw_pin_config();

	turn_on_bar_graph_led(bar_graph_led_6_pin);

	while (1)
	{
		if ( interrupt_switch_pressed() )
		{
			turn_off_bar_graph_led(bar_graph_led_2_pin);
			turn_on_bar_graph_led(bar_graph_led_8_pin);

			_delay_ms(50);
		}
		else
		{
			turn_on_bar_graph_led(bar_graph_led_2_pin);
			turn_off_bar_graph_led(bar_graph_led_8_pin);
		}
	}
}
//---------------------------------- END ------------------------------------------------------------------