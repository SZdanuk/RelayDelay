/*
 * main.h
 *
 * Created: 15.09.2023 12:19:04
 *  Author: Sebastian Zdanuk
 */ 


#ifndef MAIN_H_
#define MAIN_H_

#include <stdint.h>
#include <avr/interrupt.h>
#define F_CPU 1000000
#include <util/delay.h>

#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#include <avr/io.h>

typedef uint8_t err_t;
uint32_t volatile timer_global_value;

#define SET_PIN_INPUT(port, pin)  (port &= ~(1 << pin))
#define SET_PIN_OUTPUT(port, pin) (port |= (1 << pin))
	
#define RELAY1_ON		(PORTB |= (1 << PB0))
#define RELAY1_OFF		(PORTB &= ~(1 << PB0))
#define RELAY2_ON		(PORTD |= (1 << PD4))
#define RELAY2_OFF		(PORTD &= ~(1 << PD4))
#define TP_PB1_ON		(PORTB |= (1 << PB1))
#define TP_PB1_OFF		(PORTB &= ~(1 << PB1))
#define TP_PB6_ON		(PORTB |= (1 << PB6))
#define TP_PB6_OFF		(PORTB &= ~(1 << PB6))
#define LED_MODE_1_ON	(PORTC |= (1 << PC0))
#define LED_MODE_1_OFF	(PORTC &= ~(1 << PC0))
#define LED_MODE_2_ON	(PORTC |= (1 << PC4))
#define LED_MODE_2_OFF	(PORTC &= ~(1 << PC4))
#define LED_MODE_3_ON	(PORTB |= (1 << PB2))
#define LED_MODE_3_OFF	(PORTB &= ~(1 << PB2))
#define LED_STATUS_ON	(PORTC |= (1 << PC5))
#define LED_STATUS_OFF	(PORTC &= ~(1 << PC5))
#define LED_STATUS_TOG  (PORTC ^= (1 << PC5))

#define TIMER_ON TCCR1B |= ((1 << CS11) | (1 << CS10));   // Ustawienie preskalera na 64
#define TIMER_OFF TCCR1B &= ~((1 << CS11) | (1 << CS10))

#endif /* MAIN_H_ */