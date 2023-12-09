/*
 * functions.c
 *
 * Created: 15.09.2023 12:20:30
 *  Author: Sebastian Zdanuk
 */ 

#include "functions.h"
#define F_CPU 1000000
#include <util/delay.h>
#include "main.h"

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
	
	//TIMER, przerwania co 1s
	#define PRESCALER 64
	#define TIMER_COUNT F_CPU / PRESCALER - 1  // Wartoœæ rejestru OCR1A dla 1-sekundowego przerwania
	
	TCCR1B |= (1 << WGM12);   // Tryb CTC
	//TCCR1B |= (1 << CS11) | (1 << CS10);   // Ustawienie preskalera na 64
	OCR1A = TIMER_COUNT;    // Ustawienie wartoœci rejestru porównawczego
	TIMSK |= (1 << OCIE1A);  // Zezwolenie na przerwania od porównania

}


/*
Odczyt wejœæ uC
*/

inputData_t readInputs()
{
	inputData_t inputs;
	/*
	inputs.switchA_Code1 = !(PIND & (1 << PIND0));
	inputs.switchA_Code2 = !(PIND & (1 << PIND1));
	inputs.switchA_Code4 = !(PIND & (1 << PIND2));
	inputs.switchA_Code8 = !(PIND & (1 << PIND3));
	
	inputs.switchB_Code1 = !(PINB & (1 << PINB7));
	inputs.switchB_Code2 = !(PIND & (1 << PIND5));
	inputs.switchB_Code4 = !(PIND & (1 << PIND6));
	inputs.switchB_Code8 = !(PIND & (1 << PIND7));
	*/
	inputs.input1 = !(PINC & (1 << PINC1));
	inputs.input2 = !(PINC & (1 << PINC2));
	inputs.input3 = !(PINC & (1 << PINB3));

	return inputs;
}

/*
Przeliczenie odczytanych wejœæ na wartoœci liczbowe
*/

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


/*
Ustawienie wyjœæ
*/

void setOutputs(outputData_t outputs)
{
	outputs.relay1			?	RELAY1_ON : RELAY1_OFF;
	outputs.relay2			?	RELAY2_ON : RELAY2_OFF;
	outputs.outLEDstatus	?	LED_STATUS_ON : LED_STATUS_OFF;
	outputs.outLEDmode1		?	LED_MODE_1_ON : LED_MODE_1_OFF;
	outputs.outLEDmode2		?	LED_MODE_2_ON : LED_MODE_2_OFF;
	outputs.outLEDmode3		?	LED_MODE_3_ON : LED_MODE_3_OFF;
	outputs.testPoint_PB1	?	TP_PB1_ON : TP_PB1_OFF;
	outputs.testPoint_PB6	?	TP_PB6_ON : TP_PB6_OFF;
	
}

/*
Sprawdzanie b³êdów
*/

uint8_t checkForErrors(inputProcessedData_t inData)
{
	
	uint8_t error = 0;
	
	//CHECK #1	-	Values 0 - 9
	if( (inData.switchA_Data < 10) && (inData.switchA_Data >= 0) )
	{
		error = 0;
	}
	else
	{
		return 1;
	}
	
	//CHECK #2	-	Values 0 - 9
	if( (inData.switchB_Data < 10) && (inData.switchB_Data >= 0) )
	{
		error = 0;		
	}
	else
	{
		return 2;
	}
	
	//CHECK #3	-	Value 0 or 1
	if( (inData.input1	==	0) || (inData.input1	==	1) )
	{
		error = 0;
	}
	else
	{
		return 3;
	}
	
	//CHECK #4	-	Value 0 or 1
	if( (inData.input2	==	0) || (inData.input2	==	1) )
	{
		error = 0;
	}
	else
	{
		return 4;
	}
	
	//CHECK #5	-	Value 0 or 1
	if( (inData.input3	==	0) || (inData.input3	==	1) )
	{
		error = 0;
	}
	else
	{
		return 5;
	}
	
	//CHECK #6	-	Zworka mo¿e byæ ustawiona tylko na jednym wejœciu
	if(
	((inData.input1 == 1) && (inData.input2 == 0) && (inData.input3 == 0))	||
	((inData.input1 == 0) && (inData.input2 == 1) && (inData.input3 == 0))	||
	((inData.input1 == 0) && (inData.input2 == 0) && (inData.input3 == 1))	)
	{
		error = 0;
	}
	else
	{
		return 6;
	}
	
	//CHECK #7 - Prze³¹czniki obrotowe ustawione na 0
	if((inData.switchA_Data == 0) || (inData.switchB_Data == 0))
	{
		
		return 7;
		
	}
	
return 0;	
}

outputData_t processData(inputProcessedData_t data)
{
	
	static uint32_t relay_delay_time;
	static outputData_t outputData;
	//#TIME
	relay_delay_time = time_to_seconds(data);	// To tez
	
	
	//#LEDS
	(data.input1 == TRUE) ? (outputData.outLEDmode1 = 1) : (outputData.outLEDmode1 = 0);
	(data.input2 == TRUE) ? (outputData.outLEDmode2 = 1) : (outputData.outLEDmode2 = 0);
	(data.input3 == TRUE) ? (outputData.outLEDmode3 = 1) : (outputData.outLEDmode3 = 0);

	//#MODE 1
	//funkcja prototypowa
		if(data.input1 == TRUE)
		{
			sei();  // ISR start
			TIMER_ON;
			outputData.relay1 = 1;
			outputData.relay2 = 1;
			if(timer_global_value == relay_delay_time)
			{
				cli();	// ISR stop
				TIMER_OFF;
				outputData.relay1 = 0;
				outputData.relay2 = 0;
				
				while(1)
				{
					// Nieskoñczona pêtla w której blokujemy procesor
					// Coœtu jeszcze do ustawiania
				}
			}
		}
		
	//#MODE 2
	//funkcja prototypowa
	if(data.input2 == TRUE)
	{
		sei();  // ISR start
		TIMER_ON;
		outputData.relay1 = 0;
		outputData.relay2 = 0;
		if(timer_global_value == relay_delay_time)
		{
			cli();
			TIMER_OFF;
			outputData.relay1 = 1;
			outputData.relay2 = 1;
				
			while(1)
			{
				// Nieskoñczona pêtla w której blokujemy procesor
				// Coœtu jeszcze do ustawiania
			}
		}
	}
		
	//#MODE 3
	//funkcja prototypowa
	if(data.input3 == TRUE)
	{
		
		sei();  // ISR start
		TIMER_ON;
		
		if(timer_global_value == relay_delay_time)
		{
			
			outputData.relay1 ^= outputData.relay1;
			outputData.relay2 ^= outputData.relay2;
			timer_global_value = 0;
			
		}
	}
	
	
	
	return outputData;
}

/*
Wy³¹czenie wyjœæ
*/

void all_outputs_off()
{
	
	RELAY1_OFF;
	RELAY2_OFF;
	TP_PB1_OFF;
	TP_PB6_OFF;
	LED_MODE_1_OFF;
	LED_MODE_2_OFF;
	LED_MODE_3_OFF;
	LED_STATUS_OFF;	
	
}


/* Przeliczenie wartoœci z wejœcia na sekundy */

// Switch A : 0 - Urzadzenie wy³¹czone
// Switch A : 1 - 9 - Wartoœæ do przeliczenia
// Switch B : 0 - Urzadzenie wy³¹czone

// Switch B : 1 - A*1 [s]		1-9s
// Switch B : 2 - A*10 [s]		10-90s
// Switch B : 3 - A*100 [s]		100-900s	(100s - 15min)

// Switch B : 4 - A*1 [min]		1-9min
// Switch B : 5 - A*10 [min]	10-90min	(10min - 1,5h)
// Switch B : 6 - A*100 [min]	100-900min  (100min - 15h)

// Switch B : 7 - A*1 [h]		1-9h
// Switch B : 8 - A*10 [h]		10-90h		(10h - 3,75day)
// Switch B : 9 - A*100 [h]		100-900h	(4,16day - 37,5day)

uint32_t time_to_seconds(inputProcessedData_t data)
{
	uint32_t time = 0;
	
	if((data.switchA_Data == 0) || (data.switchB_Data == 0))return 0;	//Wartoœæ niew³aœciwa, urz¹dzenie wy³¹czone
	
	switch(data.switchB_Data)
	{
		/* Sekundy */
		
		case 1:
		time = data.switchA_Data * 1;
		break;
		case 2:
		time = data.switchA_Data * 10;		
		break;
		case 3:
		time = data.switchA_Data * 100;
		break;
		
		/* Minuty */
		
		case 4:
		time = data.switchA_Data * 60;
		break;
		case 5:
		time = data.switchA_Data * 600;
		break;
		case 6:
		time = data.switchA_Data * 6000;
		break;
		
		/* Godziny */
		
		case 7:
		time = data.switchA_Data * 3600;
		break;
		case 8:
		time = data.switchA_Data * 36000;
		break;
		case 9:
		time = data.switchA_Data * 360000;
		break;
		default:
		break;
				
		
	}
	
	return time;	
}


/*
Error 1,2:	STATUS LED jedno migniêcie co dwie sekundy - Informacja z wejœcia (0 - 9) ma wartoœæ wiêksza ni¿ 9
Error 3,4,5:STATUS LED dwa migniêcia co dwie sekundy - Informacja z wejœcia (zworka) ma inn¹ wartoœæ ni¿ 0 i 1
Error 6:	STATUS LED trzy migniêcia co dwie sekundy - Brak jednej zworki na wejœciu.
Error 7:	Linijka œwietlna na ledach mode - Informacja z któregoœ wejœcia wynosi 0 (urz¹dzenie wy³¹czone).
*/

void errorHandler(uint8_t error)
{
	
	#define TIME_DELAY_SHORT	333
	#define TIME_DELAY_LONG		2000
	
	all_outputs_off();
	
	
	switch(error)
	{
		case 1:
		case 2:
			while(1)
			{
				LED_STATUS_ON;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_OFF;
				_delay_ms(TIME_DELAY_LONG);
			}
			break;
		case 3:
		case 4:
		case 5:
			while(1)
			{
				LED_STATUS_ON;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_OFF;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_ON;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_OFF;
				_delay_ms(TIME_DELAY_LONG);
			}
			break;
		case 6:
			while(1)
			{
				LED_STATUS_ON;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_OFF;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_ON;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_OFF;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_ON;
				_delay_ms(TIME_DELAY_SHORT);
				LED_STATUS_OFF;
				_delay_ms(TIME_DELAY_LONG);
			}
		case 7:
		while(1)
		{
			LED_MODE_1_ON;
			_delay_ms(TIME_DELAY_SHORT);
			LED_MODE_2_ON;
			_delay_ms(TIME_DELAY_SHORT);
			LED_MODE_3_ON;
			_delay_ms(TIME_DELAY_SHORT);
			LED_MODE_1_OFF;
			_delay_ms(TIME_DELAY_SHORT);
			LED_MODE_2_OFF;
			_delay_ms(TIME_DELAY_SHORT);
			LED_MODE_3_OFF;
			_delay_ms(TIME_DELAY_LONG);
		}
		
		
	}
	
	
}
