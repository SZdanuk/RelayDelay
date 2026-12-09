/*
 * logic.c - przekaznik czasowy: automat stanow + przeliczanie czasu
 */
#include "logic.h"
#include <string.h>

uint32_t time_to_seconds(uint8_t sw_a, uint8_t sw_b)
{
	/*
	 * B: 1..3 sekundy, 4..6 minuty, 7..9 godziny
	 *    w grupie: x1, x10, x100
	 * czas = A * mnoznik * jednostka   (A = 1..9)
	 * Maksimum: 9 * 100 * 3600 = 3 240 000 s (37,5 doby)
	 */
	uint8_t  group;
	uint8_t  step;
	uint32_t mult;
	uint32_t unit;

	if (sw_a < 1 || sw_a > 9 || sw_b < 1 || sw_b > 9)
		return 0;

	group = (uint8_t)((sw_b - 1) / 3);
	step  = (uint8_t)((sw_b - 1) % 3);

	mult = (step == 0) ? 1UL : (step == 1) ? 10UL : 100UL;
	unit = (group == 0) ? 1UL : (group == 1) ? 60UL : 3600UL;

	/* rzutowanie na 32 bity - na AVR int ma tylko 16 bitow */
	return (uint32_t)sw_a * mult * unit;
}

relay_mode_t config_mode(const config_t *cfg)
{
	switch (cfg->jumpers & 0x07)
	{
		case 0x01: return MODE_PULSE;
		case 0x02: return MODE_ON_DELAY;
		case 0x04: return MODE_CYCLIC;
		default:   return MODE_NONE;
	}
}

error_code_t config_validate(const config_t *cfg)
{
	if (cfg->sw_a > 9)                    return ERR_SWITCH_A_RANGE;
	if (cfg->sw_b > 9)                    return ERR_SWITCH_B_RANGE;
	if (config_mode(cfg) == MODE_NONE)    return ERR_JUMPERS;
	if (cfg->sw_a == 0 || cfg->sw_b == 0) return ERR_SWITCH_ZERO;
	return ERR_NONE;
}

static bool cfg_equal(const config_t *a, const config_t *b)
{
	return a->sw_a == b->sw_a && a->sw_b == b->sw_b && a->jumpers == b->jumpers;
}

void rc_init(relay_ctrl_t *rc)
{
	memset(rc, 0, sizeof(*rc));
	rc->state = ST_INIT;
	rc->mode  = MODE_NONE;
	rc->error = ERR_NONE;
}

/* Przyjecie nowych nastaw i start od zera.
 * preticks: ile tickow minelo od pierwszej probki tych nastaw (filtr),
 * zeby czas liczyl sie od momentu zmiany, a nie od momentu akceptacji. */
static void restart(relay_ctrl_t *rc, uint8_t preticks)
{
	rc->active      = rc->candidate;
	rc->have_active = true;
	rc->elapsed_s   = 0;
	rc->sub_ticks   = preticks;
	rc->error       = config_validate(&rc->active);

	if (rc->error != ERR_NONE)
	{
		rc->state    = ST_ERROR;
		rc->mode     = MODE_NONE;
		rc->period_s = 0;
		rc->relays   = false;
		rc->restart_flash = 0;
		return;
	}

	rc->mode     = config_mode(&rc->active);
	rc->period_s = time_to_seconds(rc->active.sw_a, rc->active.sw_b);
	rc->state    = ST_RUNNING;
	rc->relays   = (rc->mode == MODE_PULSE);   /* tryb 1 startuje z zalaczonymi */
	rc->restart_flash = RESTART_FLASH_TICKS;   /* widoczny znak: odliczanie od zera */
}

void rc_step(relay_ctrl_t *rc, const config_t *raw)
{
	if (rc->restart_flash > 0)
		rc->restart_flash--;

	/* 1. filtr nastaw: przyjmujemy dopiero po CFG_STABLE_TICKS takich samych probkach */
	if (!cfg_equal(raw, &rc->candidate))
	{
		rc->candidate = *raw;
		rc->stable    = 1;
	}
	else if (rc->stable < CFG_STABLE_TICKS)
	{
		rc->stable++;
	}

	if (rc->stable >= CFG_STABLE_TICKS &&
	    (!rc->have_active || !cfg_equal(&rc->candidate, &rc->active)))
	{
		restart(rc, (uint8_t)(CFG_STABLE_TICKS - 1u));
	}

	/* 2. odliczanie czasu */
	if (rc->state == ST_RUNNING && ++rc->sub_ticks >= TICKS_PER_SECOND)
	{
		rc->sub_ticks = 0;

		if (++rc->elapsed_s >= rc->period_s)
		{
			switch (rc->mode)
			{
				case MODE_PULSE:
					rc->relays = false;
					rc->state  = ST_DONE;
					break;
				case MODE_ON_DELAY:
					rc->relays = true;
					rc->state  = ST_DONE;
					break;
				case MODE_CYCLIC:
					rc->relays    = !rc->relays;
					rc->elapsed_s = 0;
					break;
				default:
					break;
			}
		}
	}
}
