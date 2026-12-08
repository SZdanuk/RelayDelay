/*
 * hal.h - jedyne miejsce, ktore dotyka rejestrow ATmega8
 */
#ifndef HAL_H_
#define HAL_H_

#include "types.h"

void     hal_init(void);                         /* piny, Timer1 (tick 100 ms), watchdog, sleep */
config_t hal_read_config(void);                  /* odczyt przelacznikow i zworek               */
void     hal_write_outputs(const outputs_t *o);  /* przekazniki i diody                         */
void     hal_wait_tick(void);                    /* usypia CPU do nastepnego ticku 100 ms       */
void     hal_watchdog_kick(void);

#endif /* HAL_H_ */
