/*
 * logic.h - czysta logika przekaznika czasowego (bez dostepu do rejestrow).
 * Wywolywana co 100 ms. Dzieki temu da sie ja testowac na PC.
 */
#ifndef LOGIC_H_
#define LOGIC_H_

#include "types.h"

#define TICKS_PER_SECOND  10u  /* tick = 100 ms                                        */
#define CFG_STABLE_TICKS   3u  /* nastawy musza byc stabilne 3 ticki (300 ms) zanim je przyjmiemy */
#define RESTART_FLASH_TICKS 5u /* po (re)starcie odliczania wszystkie diody swieca 500 ms        */

typedef enum
{
	ST_INIT,     /* czekamy na stabilne nastawy po starcie */
	ST_RUNNING,  /* odliczanie / praca                       */
	ST_DONE,     /* tryb 1 lub 2 zakonczony - czeka na zmiane nastaw */
	ST_ERROR     /* nieprawidlowe nastawy - znikaja po poprawieniu   */
} ctrl_state_t;

typedef struct
{
	ctrl_state_t state;
	relay_mode_t mode;
	error_code_t error;
	bool         relays;      /* wspolny stan przekaznikow 1 i 2 */
	uint32_t     period_s;    /* nastawiony czas [s]             */
	uint32_t     elapsed_s;   /* ile sekund juz uplynelo         */
	uint8_t      sub_ticks;   /* ticki w biezacej sekundzie; 0 = wlasnie minela pelna sekunda */
	uint8_t      restart_flash; /* ile tickow jeszcze sygnalizowac start odliczania */
	uint8_t      stable;      /* ile ticków z rzedu te same nastawy */
	bool         have_active;
	config_t     candidate;
	config_t     active;
} relay_ctrl_t;

/* Przeliczenie nastaw na sekundy; 0 jesli nastawy niepoprawne lub A/B = 0 */
uint32_t time_to_seconds(uint8_t sw_a, uint8_t sw_b);

/* Walidacja nastaw; kolejnosc sprawdzania jak w oryginale */
error_code_t config_validate(const config_t *cfg);

/* Wybrany tryb ze zworek (MODE_NONE gdy brak albo wiecej niz jedna) */
relay_mode_t config_mode(const config_t *cfg);

void rc_init(relay_ctrl_t *rc);

/* Jeden krok = jeden tick 100 ms. raw = swiezo odczytane nastawy. */
void rc_step(relay_ctrl_t *rc, const config_t *raw);

#endif /* LOGIC_H_ */
