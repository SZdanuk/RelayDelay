/*
 * RelayDelay - przekaznik czasowy na ATmega8
 * Author: Sebastian Zdanuk (wersja po refaktoryzacji)
 *
 * Petla: czekaj na tick 100 ms -> odczyt nastaw -> logika -> wyjscia.
 * Nic tu nie blokuje; miedzy tickami CPU spi (Idle).
 */
#include "hal.h"
#include "logic.h"
#include "status.h"

int main(void)
{
	relay_ctrl_t rc;
	uint16_t     phase = 0;

	rc_init(&rc);
	hal_init();

	for (;;)
	{
		hal_wait_tick();

		config_t  cfg = hal_read_config();
		rc_step(&rc, &cfg);

		outputs_t out = status_compose(&rc, phase);
		hal_write_outputs(&out);

		phase = status_next_phase(phase);
		hal_watchdog_kick();
	}
}
