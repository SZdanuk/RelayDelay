/* Testy logiki na PC: make test */
#include <stdio.h>
#include <stdint.h>
#include "../src/logic.h"
#include "../src/status.h"

static int g_checks = 0, g_fail = 0;
#define CHECK(cond) do { g_checks++; if (!(cond)) { g_fail++; \
	printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

static config_t cfg(uint8_t a, uint8_t b, uint8_t j)
{
	config_t c; c.sw_a = a; c.sw_b = b; c.jumpers = j; return c;
}

/* Niezalezna tabela referencyjna (mnozniki w sekundach dla B = 1..9) */
static uint32_t ref_time(unsigned a, unsigned b)
{
	static const uint32_t m[10] = { 0, 1, 10, 100, 60, 600, 6000, 3600, 36000, 360000 };
	return (uint32_t)a * m[b];
}

static void test_time_table(void)
{
	for (unsigned b = 1; b <= 9; b++)
		for (unsigned a = 1; a <= 9; a++)
			CHECK(time_to_seconds((uint8_t)a, (uint8_t)b) == ref_time(a, b));

	CHECK(time_to_seconds(9, 6) == 54000UL);      /* przepelnienie 16-bit w oryginale */
	CHECK(time_to_seconds(9, 9) == 3240000UL);    /* 37,5 doby */
	CHECK(time_to_seconds(0, 5) == 0 && time_to_seconds(5, 0) == 0);
	CHECK(time_to_seconds(10, 1) == 0 && time_to_seconds(1, 15) == 0);
}

static void test_validate(void)
{
	CHECK(config_validate(&(config_t){ 3, 2, 1 }) == ERR_NONE);
	CHECK(config_validate(&(config_t){ 10, 2, 1 }) == ERR_SWITCH_A_RANGE);
	CHECK(config_validate(&(config_t){ 15, 2, 1 }) == ERR_SWITCH_A_RANGE);
	CHECK(config_validate(&(config_t){ 3, 12, 1 }) == ERR_SWITCH_B_RANGE);
	CHECK(config_validate(&(config_t){ 3, 2, 0 }) == ERR_JUMPERS);
	CHECK(config_validate(&(config_t){ 3, 2, 3 }) == ERR_JUMPERS);
	CHECK(config_validate(&(config_t){ 3, 2, 7 }) == ERR_JUMPERS);
	CHECK(config_validate(&(config_t){ 0, 2, 1 }) == ERR_SWITCH_ZERO);
	CHECK(config_validate(&(config_t){ 3, 0, 4 }) == ERR_SWITCH_ZERO);
	CHECK(config_mode(&(config_t){ 1, 1, 1 }) == MODE_PULSE);
	CHECK(config_mode(&(config_t){ 1, 1, 2 }) == MODE_ON_DELAY);
	CHECK(config_mode(&(config_t){ 1, 1, 4 }) == MODE_CYCLIC);
}

static void test_pulse(void)   /* tryb 1, 2 s */
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(2, 1, 1);
	for (int t = 1; t <= 60; t++)
	{
		rc_step(&rc, &c);
		if (t < 3)        { CHECK(!rc.relays && rc.state == ST_INIT); }
		else if (t < 20)  { CHECK(rc.relays && rc.state == ST_RUNNING); }
		else              { CHECK(!rc.relays && rc.state == ST_DONE); }
	}
}

static void test_on_delay(void)   /* tryb 2, 3 s */
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(3, 1, 2);
	for (int t = 1; t <= 60; t++)
	{
		rc_step(&rc, &c);
		if (t < 30) { CHECK(!rc.relays); }
		else        { CHECK(rc.relays && rc.state == ST_DONE); }
	}
}

static void test_cyclic(void)   /* tryb 3, 1 s */
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(1, 1, 4);
	for (int t = 1; t <= 200; t++)
	{
		rc_step(&rc, &c);
		bool expect = (t >= 10) && (((t / 10) % 2) == 1);
		CHECK(rc.relays == expect);
	}
}

static void test_minutes(void)   /* 1 min = 600 tickow */
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(1, 4, 1);
	for (int t = 1; t <= 700; t++)
	{
		rc_step(&rc, &c);
		if (t < 3) { CHECK(!rc.relays); }
		else if (t < 600) { CHECK(rc.relays); }
		else { CHECK(!rc.relays && rc.state == ST_DONE); }
	}
}

static void test_longest(void)   /* 900 h bez zadnego przepelnienia */
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(9, 9, 1);
	const uint32_t total = 3240000UL * TICKS_PER_SECOND;
	for (uint32_t t = 1; t <= total; t++)
	{
		rc_step(&rc, &c);
		if (t == total - 1) { CHECK(rc.relays && rc.state == ST_RUNNING); }
	}
	CHECK(!rc.relays && rc.state == ST_DONE);
}

static void test_change_restarts(void)
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(1, 1, 1);
	for (int t = 0; t < 30; t++) rc_step(&rc, &c);
	CHECK(rc.state == ST_DONE && !rc.relays);

	c = cfg(2, 1, 1);                       /* zmiana nastaw -> start od nowa */
	for (int t = 1; t <= 40; t++)
	{
		rc_step(&rc, &c);
		if (t >= 3 && t < 20) { CHECK(rc.relays && rc.state == ST_RUNNING); }
		if (t >= 20)          { CHECK(!rc.relays && rc.state == ST_DONE); }
	}
}

static void test_error_and_recovery(void)
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t good = cfg(5, 1, 1);
	config_t bad  = cfg(5, 1, 3);
	for (int t = 0; t < 10; t++) rc_step(&rc, &good);
	CHECK(rc.relays);

	for (int t = 0; t < 3; t++) rc_step(&rc, &bad);
	CHECK(rc.state == ST_ERROR && rc.error == ERR_JUMPERS && !rc.relays);

	for (int t = 0; t < 3; t++) rc_step(&rc, &good);   /* poprawione -> wraca */
	CHECK(rc.state == ST_RUNNING && rc.error == ERR_NONE && rc.relays);

	config_t zero = cfg(0, 1, 1);
	for (int t = 0; t < 3; t++) rc_step(&rc, &zero);
	CHECK(rc.state == ST_ERROR && rc.error == ERR_SWITCH_ZERO);

	config_t range = cfg(12, 1, 1);
	for (int t = 0; t < 3; t++) rc_step(&rc, &range);
	CHECK(rc.state == ST_ERROR && rc.error == ERR_SWITCH_A_RANGE);
}

static void test_glitch_filter(void)
{
	/* chwilowy zaklocony odczyt (2 ticki) nie restartuje odliczania */
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(5, 1, 1), g = cfg(6, 1, 1);
	int t = 0;
	for (; t < 20; t++) rc_step(&rc, &c);
	rc_step(&rc, &g); rc_step(&rc, &g); t += 2;
	for (; t < 49; t++) { rc_step(&rc, &c); CHECK(rc.relays); }
	rc_step(&rc, &c); t++;                           /* tick 50 = 5 s od startu */
	CHECK(!rc.relays && rc.state == ST_DONE);

	/* ciagle migotanie nigdy nie zostaje przyjete */
	rc_init(&rc);
	config_t x = cfg(1, 1, 1), y = cfg(2, 1, 1);
	for (int i = 0; i < 100; i++) rc_step(&rc, (i & 1) ? &x : &y);
	CHECK(rc.state == ST_INIT && !rc.relays);
}

static void test_status(void)
{
	relay_ctrl_t rc; rc_init(&rc);
	outputs_t o;

	/* kod 1 (zakres): 1 mignięcie 300 ms, 2 s przerwy, cykl 23 ticki */
	rc.state = ST_ERROR; rc.error = ERR_SWITCH_A_RANGE;
	for (uint16_t p = 0; p < 100; p++)
		CHECK(status_compose(&rc, p).led_status == ((p % 23) < 3));

	/* kod 6 (zworki): 3 mignięcia, cykl 35 ticków */
	rc.error = ERR_JUMPERS;
	for (uint16_t p = 0; p < 140; p++)
	{
		uint16_t pos = p % 35;
		bool on = (pos < 15) && ((pos % 6) < 3);
		CHECK(status_compose(&rc, p).led_status == on);
	}

	/* kod 7: linijka na diodach trybu */
	rc.error = ERR_SWITCH_ZERO;
	o = status_compose(&rc, 0);  CHECK(o.led_mode1 && !o.led_mode2 && !o.led_mode3);
	o = status_compose(&rc, 3);  CHECK(o.led_mode1 && o.led_mode2 && !o.led_mode3);
	o = status_compose(&rc, 6);  CHECK(o.led_mode1 && o.led_mode2 && o.led_mode3);
	o = status_compose(&rc, 9);  CHECK(!o.led_mode1 && o.led_mode2 && o.led_mode3);
	o = status_compose(&rc, 12); CHECK(!o.led_mode1 && !o.led_mode2 && o.led_mode3);
	o = status_compose(&rc, 20); CHECK(!o.led_mode1 && !o.led_mode2 && !o.led_mode3);
	CHECK(!o.relay1 && !o.relay2);

	/* praca: dioda trybu + heartbeat; po zakonczeniu status swieci ciagle */
	rc.state = ST_RUNNING; rc.error = ERR_NONE; rc.mode = MODE_CYCLIC; rc.relays = true;
	rc.restart_flash = 0;
	rc.sub_ticks = 0;
	o = status_compose(&rc, 7);  CHECK(o.led_mode3 && !o.led_mode1 && o.led_status && o.relay1 && o.relay2);
	rc.sub_ticks = 5;
	o = status_compose(&rc, 0);  CHECK(!o.led_status);   /* blysk zalezy od sekund, nie od fazy */
	rc.state = ST_DONE;
	o = status_compose(&rc, 5);  CHECK(o.led_status);

	/* sygnal restartu: wszystkie diody, przekazniki bez zmian */
	rc.state = ST_RUNNING; rc.restart_flash = 2; rc.relays = false;
	o = status_compose(&rc, 0);
	CHECK(o.led_mode1 && o.led_mode2 && o.led_mode3 && o.led_status && !o.relay1 && !o.relay2);

	CHECK(status_next_phase(STATUS_PHASE_PERIOD - 1) == 0);
	CHECK(STATUS_PHASE_PERIOD % 23 == 0 && STATUS_PHASE_PERIOD % 35 == 0 && STATUS_PHASE_PERIOD % 10 == 0);
}

/* Liczba blyskow statusu = liczba odliczonych sekund; start sygnalizowany 500 ms */
static void test_status_timeline(void)
{
	relay_ctrl_t rc; rc_init(&rc);
	config_t c = cfg(5, 1, 1);                 /* tryb 1, 5 s */
	int blinks = 0, flash_ticks = 0, done_at = -1;
	bool prev = false;

	for (int t = 1; t <= 80; t++)
	{
		rc_step(&rc, &c);
		outputs_t o = status_compose(&rc, (uint16_t)t);
		if (rc.restart_flash > 0) { flash_ticks++; CHECK(o.led_mode1 && o.led_mode2 && o.led_mode3 && o.led_status); continue; }
		if (rc.state == ST_RUNNING && o.led_status && !prev) blinks++;
		if (rc.state == ST_DONE && done_at < 0) done_at = t;
		prev = o.led_status;
	}
	CHECK(flash_ticks == (int)RESTART_FLASH_TICKS);
	CHECK(blinks == 4);                        /* sekundy 1..4, w 5. sekundzie DONE */
	CHECK(done_at == 50);

	/* zmiana nastaw w trakcie odliczania -> znowu sygnal restartu */
	c = cfg(6, 1, 1);
	int seen = 0;
	for (int t = 0; t < 10; t++) { rc_step(&rc, &c); if (rc.restart_flash > 0) seen++; }
	CHECK(seen == (int)RESTART_FLASH_TICKS && rc.state == ST_RUNNING);

	/* wejscie w blad nie daje sygnalu restartu, wyjscie z bledu daje */
	config_t bad = cfg(6, 1, 0);
	for (int t = 0; t < 10; t++) { rc_step(&rc, &bad); CHECK(rc.restart_flash == 0); }
	CHECK(rc.state == ST_ERROR);
	seen = 0;
	for (int t = 0; t < 10; t++) { rc_step(&rc, &c); if (rc.restart_flash > 0) seen++; }
	CHECK(seen == (int)RESTART_FLASH_TICKS);
}

int main(void)
{
	test_time_table();
	test_validate();
	test_pulse();
	test_on_delay();
	test_cyclic();
	test_minutes();
	test_longest();
	test_change_restarts();
	test_error_and_recovery();
	test_glitch_filter();
	test_status();
	test_status_timeline();

	printf("%d checks, %d failed\n", g_checks, g_fail);
	return g_fail ? 1 : 0;
}
