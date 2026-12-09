/*
 * types.h - wspolne typy (bez zaleznosci od sprzetu, kompiluja sie tez na PC)
 */
#ifndef TYPES_H_
#define TYPES_H_

#include <stdint.h>
#include <stdbool.h>

/* Surowy odczyt nastaw z plytki */
typedef struct
{
	uint8_t sw_a;      /* przelacznik obrotowy A (mnoznik), surowo 0..15 */
	uint8_t sw_b;      /* przelacznik obrotowy B (zakres),  surowo 0..15 */
	uint8_t jumpers;   /* bit0 = zworka trybu 1, bit1 = trybu 2, bit2 = trybu 3 */
} config_t;

/* Kody bledow - numeracja zgodna z oryginalnym projektem */
typedef enum
{
	ERR_NONE            = 0,
	ERR_SWITCH_A_RANGE  = 1,  /* przelacznik A > 9 */
	ERR_SWITCH_B_RANGE  = 2,  /* przelacznik B > 9 */
	ERR_JUMPERS         = 6,  /* brak zworki albo wiecej niz jedna */
	ERR_SWITCH_ZERO     = 7   /* A lub B ustawiony na 0 (urzadzenie wylaczone) */
} error_code_t;

typedef enum
{
	MODE_NONE     = 0,
	MODE_PULSE    = 1,  /* tryb 1: przekazniki ON od razu, OFF po czasie t     */
	MODE_ON_DELAY = 2,  /* tryb 2: przekazniki OFF, ON po czasie t             */
	MODE_CYCLIC   = 3   /* tryb 3: przelaczanie obu przekaznikow co czas t     */
} relay_mode_t;

/* Stan wszystkich wyjsc (logiczny, 1 = zalaczone) */
typedef struct
{
	bool relay1;
	bool relay2;
	bool led_mode1;
	bool led_mode2;
	bool led_mode3;
	bool led_status;
} outputs_t;

#endif /* TYPES_H_ */
