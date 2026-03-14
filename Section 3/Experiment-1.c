/*! \mainpage Section-3 Experiment-1: ADC Interfacing
 *
 * @author     e-Yantra Team
 * @date       2020/01/31
 */

#include "firebird_simulation.h"
#include <stdbool.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h"
#include "uart.h"


/**
 * Configure white line sensor pins as input and disable pull-ups
 */
void wl_sensors_port_config(){
	
	wl_sensors_ddr_reg &= ~((1 << left_wl_sensor_pin) |
							(1 << center_wl_sensor_pin) |
							(1 << right_wl_sensor_pin));
	
	wl_sensors_port_reg &= ~((1 << left_wl_sensor_pin) |
							 (1 << center_wl_sensor_pin) |
							 (1 << right_wl_sensor_pin));
}


/**
 * Configure IR proximity sensor pins as input and disable pull-ups
 */
void ir_prox_sensors_port_config(){
	
	ir_prox_3_4_sensors_ddr_reg &= ~((1 << ir_prox_3_sensor_pin) |
									(1 << ir_prox_4_sensor_pin));
	
	ir_prox_3_4_sensors_port_reg &= ~((1 << ir_prox_3_sensor_pin) |
									 (1 << ir_prox_4_sensor_pin));
	
	ir_prox_5_sensor_ddr_reg &= ~(1 << ir_prox_5_sensor_pin);
	
	ir_prox_5_sensor_port_reg &= ~(1 << ir_prox_5_sensor_pin);
}


/**
 * Initialize ADC
 */
void adc_init(){

	ADCSRA_reg = (1 << ADEN_bit) |
				 (1 << ADPS2_bit) |
				 (1 << ADPS1_bit);

	ADCSRB_reg = 0x00;

	ADMUX_reg = (1 << REFS0_bit);

	ADMUX_reg |= (1 << ADLAR_bit);

	ACSR_reg = (1 << ACD_bit);
}


/**
 * Select ADC channel
 */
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


/**
 * Start ADC conversion
 */
void start_adc(void){

	ADCSRA_reg |= (1 << ADSC_bit);
}


/**
 * Check if ADC conversion finished
 */
bool check_adc_conversion_complete(void){

	if(ADCSRA_reg & (1 << ADIF_bit))
		return true;
	else
		return false;
}


/**
 * Read ADC 8-bit result
 */
unsigned char read_adc_converted_data(void){

	unsigned char adc_8bit_data;

	adc_8bit_data = ADCH_reg;

	return adc_8bit_data;
}


/**
 * Reset ADC registers
 */
void reset_adc_config_registers(void){

	ADCSRA_reg |= (1 << ADIF_bit);

	ADCSRB_reg &= ~(1 << MUX5_bit);

	ADMUX_reg &= 0xE0;
}


/**
 * Convert analog data
 */
unsigned char convert_analog_channel_data(unsigned char sensor_channel_number){

	unsigned char adc_8bit_data;

	select_adc_channel(sensor_channel_number);

	start_adc();

	while(!(check_adc_conversion_complete()));

	adc_8bit_data = read_adc_converted_data();

	reset_adc_config_registers();

	return adc_8bit_data;
}


/**
 * MAIN FUNCTION
 */
int main(void) {

	wl_sensors_port_config();
	ir_prox_sensors_port_config();

	adc_init();

	lcd_port_config();
	lcd_init();

	uart_init(UBRR_VALUE);

	unsigned char left_wl_sensor_data, center_wl_sensor_data, right_wl_sensor_data;

	unsigned char ir_prox_3_sensor_data, ir_prox_4_sensor_data, ir_prox_5_sensor_data;

	char tx_buffer[25];

	while(1)
	{

		left_wl_sensor_data   = convert_analog_channel_data(left_wl_sensor_channel);
		center_wl_sensor_data = convert_analog_channel_data(center_wl_sensor_channel);
		right_wl_sensor_data  = convert_analog_channel_data(right_wl_sensor_channel);

		ir_prox_3_sensor_data = convert_analog_channel_data(ir_prox_3_sensor_channel);
		ir_prox_4_sensor_data = convert_analog_channel_data(ir_prox_4_sensor_channel);
		ir_prox_5_sensor_data = convert_analog_channel_data(ir_prox_5_sensor_channel);


		lcd_numeric_value(1,1,left_wl_sensor_data,3);
		lcd_numeric_value(1,5,center_wl_sensor_data,3);
		lcd_numeric_value(1,9,right_wl_sensor_data,3);

		lcd_numeric_value(2,1,ir_prox_3_sensor_data,3);
		lcd_numeric_value(2,5,ir_prox_4_sensor_data,3);
		lcd_numeric_value(2,9,ir_prox_5_sensor_data,3);

		sprintf(tx_buffer,"Center WL data: %03d\n",center_wl_sensor_data);
		uart_tx_string(tx_buffer);
	}
}