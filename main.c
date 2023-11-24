/*
 * RelayDelay.c
 *
 * Created: 15.09.2023 11:56:06
 * Author : Sebastian Zdanuk
 */ 
#include "main.h"
#include "functions.h"
#include "app.h"
#include <stdint.h>
//avrdude avrdude -p atmega8 -c usbasp -P usb  -B 1500  -U flash:w:"C:\Users\Sebastian Zdanuk\Documents\GitHub\RelayDelay\RelayDelay\Release\RelayDelay.hex":i
//avrdude -c usbasp -p m8 -U lfuse:w:0xE1:m -U hfuse:w:0x99:m -B 1500
#define F_CPU 1000000	//todo
#include <util/delay.h>




int main(void)
{
	
hwConfig();
err_t error_info;
_delay_ms(20);
	
	//dev
	/*
	outputData_t output;
		
	#define DELAY_MS 333
	while(1)
	{
		output.outLEDstatus = 0;
		output.outLEDmode1 = 1;
		setOutputs(output);
		_delay_ms(DELAY_MS);
		output.outLEDmode1 = 0;
		output.outLEDmode2 = 1;
		setOutputs(output);
		_delay_ms(DELAY_MS);
		output.outLEDmode2 = 0;
		output.outLEDmode3 = 1;
		setOutputs(output);
		_delay_ms(DELAY_MS);
		output.outLEDmode3 = 0;
		output.outLEDstatus = 1;
		setOutputs(output);
		_delay_ms(DELAY_MS);		
		
	}
	*/
	//end dev
	while (1) 
	{
		error_info = application();
		if(error_info != FALSE)break;
	}
	errorHandler(error_info);
}

