/*
 * timebase.h
 *
 *  Created on: Nov 11, 2026
 *      Author: Admin
 */

#ifndef INC_TIMEBASE_H_
#define INC_TIMEBASE_H_

#include <stdint.h>

#define TIMER_TICK_MS 10U

void Timebase_OnTick(void);
uint32_t get_time(void);

#endif /* INC_TIMEBASE_H_ */
