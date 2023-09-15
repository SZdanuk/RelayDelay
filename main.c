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

#define F_CPU 1000000	//todo
#include <util/delay.h>




int main(void)
{
	
hwConfig();
_delay_ms(20);
	
	while (1) 
	{
		if(application() != FALSE)break;
	}
	errorHandler(0);
}

