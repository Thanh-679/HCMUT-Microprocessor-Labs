/*
 * timebase.c
 *
 *  Created on: Nov 11, 2026
 *      Author: Admin
 */

#include "timebase.h"

static volatile uint32_t tick_count = 0;

void Timebase_OnTick(void)
{
    tick_count++;
}

uint32_t get_time(void)
{
    return tick_count * TIMER_TICK_MS;
}


