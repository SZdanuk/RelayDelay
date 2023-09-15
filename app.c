/*
 * app.c
 *
 * Created: 15.09.2023 12:30:42
 *  Author: Sebastian Zdanuk
 */ 
#include "app.h"
#include "functions.h"

int application()
{
	static inputProcessedData_t inData;
	inData = recalculateInputs(readInputs());
	
	
	
	return 0;
}
