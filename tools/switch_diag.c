/* Diagnostyka nastaw RelayDelay (ATmega8, 1 MHz RC). Przekazniki zawsze wylaczone.
 * Cykl: D5 (PC0) mruga A razy, D6 (PC4) mruga B razy, D7 (PB2) mruga numer zworki.
 * Wartosc 0 = jedno dlugie (1 s) swiecenie. Zworka zla (brak/kilka) = dlugie swiecenie D7.
 * Status (PC5): krotki blysk na poczatku cyklu; swieci caly cykl, jesli w poprzednim
 * cyklu odczyt A/B/zworek zmienil sie choc raz (niestabilny styk). */
#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

typedef struct { uint8_t a, b, j; } cfg_t;

static cfg_t snap;
static uint8_t unstable;

static cfg_t read_cfg(void)
{
	uint8_t b = (uint8_t)~PINB, c = (uint8_t)~PINC, d = (uint8_t)~PIND;
	cfg_t r;
	r.a = d & 0x0F;
	r.b = (uint8_t)(((b >> 7) & 1u) | (((d >> 5) & 1u) << 1) |
	                (((d >> 6) & 1u) << 2) | (((d >> 7) & 1u) << 3));
	r.j = (c >> 1) & 0x07;
	return r;
}

/* czekanie z probkowaniem co 10 ms */
static void wait10(uint16_t n)
{
	while (n--) {
		cfg_t r = read_cfg();
		if (r.a != snap.a || r.b != snap.b || r.j != snap.j)
			unstable = 1;
		_delay_ms(10);
	}
}

static void led(volatile uint8_t *port, uint8_t bit, uint8_t on)
{
	if (on) *port |= _BV(bit); else *port &= (uint8_t)~_BV(bit);
}

static void show(volatile uint8_t *port, uint8_t bit, uint8_t n)
{
	if (n == 0) { led(port, bit, 1); wait10(100); led(port, bit, 0); }
	while (n--) { led(port, bit, 1); wait10(25); led(port, bit, 0); wait10(35); }
	wait10(100);
}

int main(void)
{
	PORTB = _BV(PB7) | _BV(PB3) | _BV(PB4) | _BV(PB5);
	DDRB  = _BV(PB0) | _BV(PB1) | _BV(PB2) | _BV(PB6);
	PORTC = _BV(PC1) | _BV(PC2) | _BV(PC3);
	DDRC  = _BV(PC0) | _BV(PC4) | _BV(PC5);
	PORTD = (uint8_t)~_BV(PD4);
	DDRD  = _BV(PD4);
	_delay_ms(50);
	snap = read_cfg();

	for (;;) {
		uint8_t was_unstable = unstable;
		unstable = 0;
		snap = read_cfg();

		led(&PORTC, PC5, 1);
		if (!was_unstable) { wait10(10); led(&PORTC, PC5, 0); }
		wait10(40);

		show(&PORTC, PC0, snap.a);
		show(&PORTC, PC4, snap.b);
		switch (snap.j) {
			case 1:  show(&PORTB, PB2, 1); break;
			case 2:  show(&PORTB, PB2, 2); break;
			case 4:  show(&PORTB, PB2, 3); break;
			default: show(&PORTB, PB2, 0); break;
		}
		led(&PORTC, PC5, 0);
		wait10(150);
	}
}
