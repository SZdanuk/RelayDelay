#include "status.h"

uint16_t status_next_phase(uint16_t phase)
{
	return (uint16_t)((phase + 1u) % STATUS_PHASE_PERIOD);
}

/* n mignięć po 300 ms (przerwa 300 ms), potem 2 s przerwy - jak w oryginale */
static bool blink_code(uint8_t n, uint16_t phase)
{
	uint16_t cycle  = (uint16_t)((n - 1u) * 6u + 3u + 20u);
	uint16_t active = (uint16_t)(n * 6u - 3u);
	uint16_t pos    = (uint16_t)(phase % cycle);

	return (pos < active) && ((pos % 6u) < 3u);
}

outputs_t status_compose(const relay_ctrl_t *rc, uint16_t phase)
{
	outputs_t o = { false, false, false, false, false, false };

	switch (rc->state)
	{
		case ST_RUNNING:
		case ST_DONE:
			o.relay1    = rc->relays;
			o.relay2    = rc->relays;
			o.led_mode1 = (rc->mode == MODE_PULSE);
			o.led_mode2 = (rc->mode == MODE_ON_DELAY);
			o.led_mode3 = (rc->mode == MODE_CYCLIC);
			/* RUNNING: blysk 100 ms w chwili zaliczenia kazdej sekundy odliczania
			 * (liczba blyskow = liczba odliczonych sekund), DONE: swieci ciagle */
			o.led_status = (rc->state == ST_DONE) ||
			               (rc->state == ST_RUNNING && rc->sub_ticks == 0);

			/* (Re)start odliczania: wszystkie diody razem przez 500 ms */
			if (rc->restart_flash > 0)
			{
				o.led_mode1 = o.led_mode2 = o.led_mode3 = o.led_status = true;
			}
			break;

		case ST_ERROR:
			if (rc->error == ERR_SWITCH_ZERO)
			{
				/* "linijka" na diodach trybu: 1,2,3 zapalaja sie, potem gasna po kolei */
				uint16_t pos = (uint16_t)(phase % 35u);
				o.led_mode1 = (pos < 9);
				o.led_mode2 = (pos >= 3 && pos < 12);
				o.led_mode3 = (pos >= 6 && pos < 15);
			}
			else if (rc->error == ERR_JUMPERS)
			{
				o.led_status = blink_code(3, phase);
			}
			else
			{
				o.led_status = blink_code(1, phase);
			}
			break;

		case ST_INIT:
		default:
			break;
	}

	return o;
}
