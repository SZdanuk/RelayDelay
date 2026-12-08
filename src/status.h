/*
 * status.h - zlozenie stanu wyjsc (przekazniki + diody) z automatu.
 * Czysta funkcja, bez dostepu do sprzetu.
 */
#ifndef STATUS_H_
#define STATUS_H_

#include "logic.h"

/* NWW cykli wzorcow (23, 35, 10 tickow) - wzorce nigdy nie "skacza" */
#define STATUS_PHASE_PERIOD 1610u

uint16_t  status_next_phase(uint16_t phase);
outputs_t status_compose(const relay_ctrl_t *rc, uint16_t phase);

#endif /* STATUS_H_ */
