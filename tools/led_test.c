/* Test LED dla RelayDelay (ATmega8, 1 MHz RC).
 * Diody wg schematu: PC5 status, PC0 tryb 1, PC4 tryb 2, PB2 tryb 3.
 * Po kolei: status -> tryb 1 -> tryb 2 -> tryb 3, kazda 300 ms. Przekazniki nieruszane. */
#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

#define LEDS_C (_BV(PC5) | _BV(PC0) | _BV(PC4))

static void all_off(void)
{
	PORTC &= ~LEDS_C;
	PORTB &= ~_BV(PB2);
}

int main(void)
{
	DDRC |= LEDS_C;
	DDRB |= _BV(PB2);

	for (;;) {
		all_off(); PORTC |= _BV(PC5); _delay_ms(300);
		all_off(); PORTC |= _BV(PC0); _delay_ms(300);
		all_off(); PORTC |= _BV(PC4); _delay_ms(300);
		all_off(); PORTB |= _BV(PB2); _delay_ms(300);
	}
}
