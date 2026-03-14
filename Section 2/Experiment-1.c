/*! \mainpage Section-2 Experiment-1: Getting started with Embedded C Programming
 *
 * @author     e-Yantra Team
 * @date       2020/02/12
 *
 * \subsection Aim
 * To get started with the Embedded C Programming and rectify the errors in the skeleton code
 * such that the Buzzer already present and interfaced on Firebird V robot turns ON and OFF at an interval of a second.
 *
 * \subsection Connections
 * Buzzer : PC3
 */

//---------------------------------- HEADER FILES -----------------------------------------------------
#include "firebird_simulation.h"     // Macro definitions for Firebird V robot
#include <util/delay.h>              // AVR delay library

//---------------------------------- FUNCTIONS ----------------------------------------------------------

/**
 * @brief Makes ONLY 'buzzer_pin' as output and initially sets it to low
 */
void buzzer_pin_config(void) {

    // Make 'buzzer_pin' as output
    buzzer_ddr_reg |= (1 << buzzer_pin);

    // Set 'buzzer_pin' to low initially
    buzzer_port_reg &= ~(1 << buzzer_pin);
}


/**
 * @brief Sets ONLY 'buzzer_pin' to high, hence turns ON the Buzzer
 */
void buzzer_on(void) {

    // Set 'buzzer_pin' to high
    buzzer_port_reg |= (1 << buzzer_pin);
}


/**
 * @brief Sets ONLY 'buzzer_pin' to low, hence turns OFF the Buzzer
 */
void buzzer_off(void) {

    // Set 'buzzer_pin' to low
    buzzer_port_reg &= ~(1 << buzzer_pin);
}


//---------------------------------- MAIN ----------------------------------------------------------------
/**
 * @brief Main Function
 *
 * Initializes the buzzer and toggles it ON and OFF every second
 */
int main(void) {

    buzzer_pin_config();          // Initialize buzzer

    while (1)
    {
        buzzer_on();              // Turn buzzer ON
        _delay_ms(1000);          // Delay 1 second

        buzzer_off();             // Turn buzzer OFF
        _delay_ms(1000);          // Delay 1 second
    }
}
//---------------------------------- END ------------------------------------------------------------------