/*! \mainpage Section-3 Experiment-2: ADC Interfacing with Interrupt */

#include "firebird_simulation.h"
#include <stdbool.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include "lcd.h"
#include "uart.h"

//---------------------------------- GLOBAL VARIABLES ---------------------------------------------------
unsigned int adc_10bit_data;


//---------------------------------- FUNCTIONS ----------------------------------------------------------

void sharp_sensor_pin_config(){

	// Make ONLY 2nd Sharp sensor pin as input
	sharp_sensor_ddr_reg &= ~(1 << sharp_sensor_pin);
	
	// Deactivate pull-up for ONLY 2nd Sharp sensor pin
	sharp_sensor_port_reg &= ~(1 << sharp_sensor_pin);
}


void adc_init(){

	// Clear global interrupt flag
	cli();

	// Enable ADC, ADC interrupt, prescaler = 64
	ADCSRA_reg = (1 << ADEN_bit) | (1 << ADIE_bit) | (1 << ADPS2_bit) | (1 << ADPS1_bit);

	// Disable MUX5 and auto trigger
	ADCSRB_reg = 0x00;

	// Select AVCC reference and clear channel bits
	ADMUX_reg = (1 << REFS0_bit);

	// Disable left adjust (needed for 10-bit result)
	ADMUX_reg &= ~(1 << ADLAR_bit);

	// Disable analog comparator
	ACSR_reg = (1 << ACD_bit);

	// Enable global interrupt
	sei();
}


void select_adc_channel(unsigned char channel_num){

	if(channel_num > 7){
		ADCSRB_reg |= (1 << MUX5_bit);
		channel_num -= 8;
	}
	else{
		ADCSRB_reg &= ~(1 << MUX5_bit);
	}

	ADMUX_reg &= 0xE0;
	ADMUX_reg |= channel_num;
}


void start_adc(void){

	ADCSRA_reg |= (1 << ADSC_bit);
}


void reset_adc_config_registers(void){

	ADCSRB_reg &= ~(1 << MUX5_bit);

	ADMUX_reg &= 0xE0;
}


ISR(ADC_vect){

	unsigned char low  = ADCL_reg;
	unsigned char high = ADCH_reg;

	adc_10bit_data = (high << 8) | low;

	reset_adc_config_registers();
}


void convert_analog_channel_data(unsigned char sensor_channel_number){

	select_adc_channel(sensor_channel_number);

	start_adc();
}


//---------------------------------- MAIN ----------------------------------------------------------------
int main(void) {
	
	sharp_sensor_pin_config();
	
	adc_init();
	
	lcd_port_config();
	lcd_init();
	
	uart_init(UBRR_VALUE);
	
	int sharp_sensor_data;
	
	char tx_raw_adc_data_buffer[25], lcd_print_raw_adc_data_string[25];
	
	convert_analog_channel_data(sharp_sensor_channel);
	
	while(1)
	{
		if ( (ADCSRA_reg & (1 << ADSC_bit)) != (1 << ADSC_bit) )
		{

			sharp_sensor_data = adc_10bit_data;

			sprintf(lcd_print_raw_adc_data_string, "Raw data: %04d", sharp_sensor_data);
			lcd_string(1,1,lcd_print_raw_adc_data_string);
			
			sprintf(tx_raw_adc_data_buffer, "Raw data: %04d\t", sharp_sensor_data);
			uart_tx_string(tx_raw_adc_data_buffer);
			
			convert_analog_channel_data(sharp_sensor_channel);
		}
	}
}