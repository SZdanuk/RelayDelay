/*
 * functions.c
 *
 * Created: 15.09.2023 12:20:30
 *  Author: Sebastian Zdanuk
 */ 

#include "functions.h"

void hwConfig()
{
	//PB
	SET_PIN_OUTPUT(DDRB, DDB0);
	SET_PIN_OUTPUT(DDRB, DDB1);
	SET_PIN_OUTPUT(DDRB, DDB2);
	SET_PIN_OUTPUT(DDRB, DDB3);	//MOSI
	SET_PIN_OUTPUT(DDRB, DDB4);	//MISO
	SET_PIN_OUTPUT(DDRB, DDB5); //SCK
	SET_PIN_OUTPUT(DDRB, DDB6);
	SET_PIN_INPUT(DDRB, DDB7);PORTD |= (1 << DDB7);
	//PC
	SET_PIN_OUTPUT(DDRC, DDC0);
	SET_PIN_INPUT(DDRC, DDC1);PORTC |= (1 << DDC1);
	SET_PIN_INPUT(DDRC, DDC2);PORTC |= (1 << DDC2);
	SET_PIN_INPUT(DDRC, DDC3);PORTC |= (1 << DDC3);
	SET_PIN_OUTPUT(DDRC, DDC4);
	SET_PIN_OUTPUT(DDRC, DDC5);
	//PD
	SET_PIN_INPUT(DDRD, DDD0);PORTD |= (1 << DDD0);
	SET_PIN_INPUT(DDRD, DDD1);PORTD |= (1 << DDD1);
	SET_PIN_INPUT(DDRD, DDD2);PORTD |= (1 << DDD2);
	SET_PIN_INPUT(DDRD, DDD3);PORTD |= (1 << DDD3);
	SET_PIN_OUTPUT(DDRD, DDD4);
	SET_PIN_INPUT(DDRD, DDD5);PORTD |= (1 << DDD5);
	SET_PIN_INPUT(DDRD, DDD6);PORTD |= (1 << DDD6);
	SET_PIN_INPUT(DDRD, DDD7);PORTD |= (1 << DDD7);
	
}

inputData_t readInputs()
{
	inputData_t inputs;
	
	inputs.switchA_Code1 = !(PIND & (1 << PIND0));
	inputs.switchA_Code2 = !(PIND & (1 << PIND1));
	inputs.switchA_Code4 = !(PIND & (1 << PIND2));
	inputs.switchA_Code8 = !(PIND & (1 << PIND3));
	
	inputs.switchB_Code1 = !(PINB & (1 << PINB7));
	inputs.switchB_Code2 = !(PIND & (1 << PIND5));
	inputs.switchB_Code4 = !(PIND & (1 << PIND6));
	inputs.switchB_Code8 = !(PIND & (1 << PIND7));
	
	inputs.input1 = !(PINC & (1 << PINC0));
	inputs.input2 = !(PINC & (1 << PINC4));
	inputs.input3 = !(PINB & (1 << PINB2));

	return inputs;
}

inputProcessedData_t recalculateInputs(inputData_t preInputs)
{
	inputProcessedData_t inputs;
	
	inputs.input1 = preInputs.input1;
	inputs.input2 = preInputs.input2;
	inputs.input3 = preInputs.input3;
	
	inputs.switchA_Data = (preInputs.switchA_Code1 << 0) | (preInputs.switchA_Code2 << 1) | (preInputs.switchA_Code4 << 2) | (preInputs.switchA_Code8 << 3);
	inputs.switchA_Data = (preInputs.switchB_Code1 << 0) | (preInputs.switchB_Code2 << 1) | (preInputs.switchB_Code4 << 2) | (preInputs.switchB_Code8 << 3);

	if(inputs.switchA_Data > 9)inputs.switchA_Data = 9;
	if(inputs.switchB_Data > 9)inputs.switchB_Data = 9;
	
	return inputs;
}

void setOutputs(outputData_t outputs)
{
	outputs.relay1	?	RELAY1_ON : RELAY1_OFF;
	
	
}