/*
 * RelayDelay.c
 *
 * Created: 15.09.2023 11:56:06
 * Author : Sebastian Zdanuk
 */ 

//avrdude avrdude -p atmega8 -c usbasp -P usb  -B 1500  -U flash:w:"C:\Users\Sebastian Zdanuk\Documents\GitHub\RelayDelay\RelayDelay\Release\RelayDelay.hex":i
//avrdude -c usbasp -p m8 -U lfuse:w:0xE1:m -U hfuse:w:0x99:m -B 1500

#include "main.h"
#include "functions.h"
#include "app.h"
#include <stdint.h>
#include <avr/interrupt.h>
#define F_CPU 1000000
#include <util/delay.h>




int main(void)
{
	
hwConfig();
err_t error_info;
all_outputs_off();
_delay_ms(20);

sei();  // W³¹czenie globalnych przerwañ

	while (1) 
	{
		error_info = application();
		if(error_info != FALSE)break;
	}
	errorHandler(error_info);
}

ISR(TIMER1_COMPA_vect)
{
		LED_STATUS_TOG;
}