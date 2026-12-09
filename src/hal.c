/*
 * hal.c - ATmega8, F_CPU = 1 MHz (wewnetrzny RC), tick = 100 ms z Timera1
 *
 * Mapa pinow (jak w oryginale):
 *   PB0 przekaznik 1      PD4 przekaznik 2
 *   PC0 LED tryb 1        PC4 LED tryb 2     PB2 LED tryb 3     PC5 LED status
 *   PB1, PB6 punkty testowe (wyjscia, stan niski)
 *   PC1, PC2, PC3 zworki trybu 1..3 (aktywne stanem niskim)
 *   Przelacznik A (1,2,4,8): PD0..PD3
 *   Przelacznik B (1,2,4,8): PB7, PD5, PD6, PD7   (aktywne stanem niskim)
 *   PB3..PB5 (MOSI/MISO/SCK) - wejscia z pull-up, zeby nie kolidowaly z programatorem ISP
 */
#include "hal.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <avr/wdt.h>

#ifndef F_CPU
#error "F_CPU musi byc zdefiniowane (Makefile: -DF_CPU=1000000UL)"
#endif

#define TICK_HZ          10UL
#define TIMER_PRESCALER  8UL
#define TIMER_TOP        (F_CPU / TIMER_PRESCALER / TICK_HZ - 1UL)   /* 1 MHz -> 12499 = dokladnie 100 ms */

#if TIMER_TOP > 65535UL
#error "TIMER_TOP nie miesci sie w 16 bitach - zmien prescaler"
#endif

#define WRITE_BIT(port, bit, on) \
	do { if (on) (port) |= (uint8_t)_BV(bit); else (port) &= (uint8_t)~_BV(bit); } while (0)

static volatile uint8_t g_ticks;

ISR(TIMER1_COMPA_vect)
{
	g_ticks++;
}

void hal_init(void)
{
	/* Watchdog najpierw: jesli fuse WDTON jest zaprogramowany, WDT juz biegnie (16 ms) */
	wdt_reset();
	wdt_enable(WDTO_1S);

	/* PORT przed DDR, zeby wyjscia startowaly w stanie niskim */
	PORTB = (uint8_t)(_BV(PB7) | _BV(PB3) | _BV(PB4) | _BV(PB5));
	DDRB  = (uint8_t)(_BV(PB0) | _BV(PB1) | _BV(PB2) | _BV(PB6));

	PORTC = (uint8_t)(_BV(PC1) | _BV(PC2) | _BV(PC3));
	DDRC  = (uint8_t)(_BV(PC0) | _BV(PC4) | _BV(PC5));

	PORTD = (uint8_t)~_BV(PD4);          /* pull-up na wszystkich wejsciach, PD4 nisko */
	DDRD  = (uint8_t)_BV(PD4);

	/* Timer1, CTC, preskaler 8, przerwanie co 100 ms */
	TCCR1A = 0;
	TCCR1B = (uint8_t)(_BV(WGM12) | _BV(CS11));
	OCR1A  = (uint16_t)TIMER_TOP;
	TIMSK |= (uint8_t)_BV(OCIE1A);

	set_sleep_mode(SLEEP_MODE_IDLE);     /* Timer1 dziala w trybie Idle */
	sei();
}

config_t hal_read_config(void)
{
	const uint8_t b = (uint8_t)~PINB;    /* odwrocone: 1 = wejscie zwarte do masy */
	const uint8_t c = (uint8_t)~PINC;
	const uint8_t d = (uint8_t)~PIND;
	config_t cfg;

	cfg.sw_a = (uint8_t)(d & 0x0F);
	cfg.sw_b = (uint8_t)(((b >> 7) & 1u) |
	                     (((d >> 5) & 1u) << 1) |
	                     (((d >> 6) & 1u) << 2) |
	                     (((d >> 7) & 1u) << 3));
	cfg.jumpers = (uint8_t)((c >> 1) & 0x07);

	return cfg;
}

void hal_write_outputs(const outputs_t *o)
{
	WRITE_BIT(PORTB, PB0, o->relay1);
	WRITE_BIT(PORTD, PD4, o->relay2);
	WRITE_BIT(PORTC, PC0, o->led_mode1);
	WRITE_BIT(PORTC, PC4, o->led_mode2);
	WRITE_BIT(PORTB, PB2, o->led_mode3);
	WRITE_BIT(PORTC, PC5, o->led_status);
}

void hal_wait_tick(void)
{
	cli();
	while (g_ticks == 0)
	{
		sleep_enable();
		sei();            /* instrukcja po sei() wykona sie przed przerwaniem -> brak wyscigu */
		sleep_cpu();
		sleep_disable();
		cli();
	}
	g_ticks--;
	sei();
}

void hal_watchdog_kick(void)
{
	wdt_reset();
}
