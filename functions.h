/*
 * functions.h
 *
 * Created: 15.09.2023 12:20:41
 *  Author: Sebastian Zdanuk
 */ 
#ifndef FUNCTIONS_H_
#define FUNCTIONS_H_

#define STATUS_LED_ON	(PORTC |= (1<<PC5))
#define STATUS_LED_OFF	(PORTC &= ~(1<<PC5))

#include "main.h"

typedef struct
{
	uint8_t switchA_Code1 : 1;
	uint8_t switchA_Code2 : 1;
	uint8_t switchA_Code4 : 1;
	uint8_t switchA_Code8 : 1;
	uint8_t switchB_Code1 : 1;
	uint8_t switchB_Code2 : 1;
	uint8_t switchB_Code4 : 1;
	uint8_t switchB_Code8 : 1;
	uint8_t input1 : 1;
	uint8_t input2 : 1;
	uint8_t input3 : 1;
	
}inputData_t;

typedef struct
{
	uint8_t switchA_Data;
	uint8_t switchB_Data;
	uint8_t input1 : 1;
	uint8_t input2 : 1;
	uint8_t input3 : 1;
	
}inputProcessedData_t;

typedef struct
{

	uint8_t relay1 : 1;
	uint8_t relay2 : 1;
	uint8_t testPoint_PB1 : 1;
	uint8_t testPoint_PB6 : 1;
	uint8_t outLEDmode1 : 1;
	uint8_t outLEDmode2 : 1;
	uint8_t outLEDmode3 : 1;
	uint8_t outLEDstatus : 1;
	
}outputData_t;

void hwConfig();
inputData_t readInputs();
inputProcessedData_t recalculateInputs(inputData_t);

void setOutputs(outputData_t);

uint8_t checkForErrors(inputProcessedData_t);

outputData_t processData(inputProcessedData_t);

void errorHandler(uint8_t);
#endif /* FUNCTIONS_H_ */