/*
 * app.c
 *
 * Created: 15.09.2023 12:30:42
 *  Author: Sebastian Zdanuk
 */ 
#include "app.h"
#include "functions.h"

uint8_t application()
{
	static inputProcessedData_t inData;
	static outputData_t outData;
	static uint8_t errorFlag = 0;	
	
	//#INPUT
	inData = recalculateInputs(readInputs());
	errorFlag = checkForErrors(inData);	
	if(errorFlag != 0)return errorFlag;
	
	//#PROCESS
	outData = processData(inData);
	
	//#OUTPUT
	//setOutputs(outData);
	
	return (uint8_t)0;
}
