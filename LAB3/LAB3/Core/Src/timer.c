/*
 * timer.c
 *
 *  Created on: Oct 28, 2026
 *      Author: Admin
 */
#include "main.h"
#include "input_reading.h"
#include "timing_config.h"


// 3 co bao Software Timer
volatile uint8_t timer1_flag = 0;
volatile uint8_t timer2_flag = 0;
volatile uint8_t timer3_flag = 0;

// 3 bo dem, don vi tick TIM2
static volatile uint32_t timer1_counter = 0;
static volatile uint32_t timer2_counter = 0;
static volatile uint32_t timer3_counter = 0;

void timer_init(void)
{
    timer1_counter = 0;
    timer2_counter = 0;
    timer3_counter = 0;

    timer1_flag = 0;
    timer2_flag = 0;
    timer3_flag = 0;
}

// duration_ms la mili giay, moi tick dai 10 ms
void setTimer1(uint32_t duration_ms)
{
    timer1_counter =
        duration_ms / TIMER_TICK_MS;
    timer1_flag = 0;
}

void setTimer2(uint32_t duration_ms)
{
    timer2_counter =
        duration_ms / TIMER_TICK_MS;
    timer2_flag = 0;
}

void setTimer3(uint32_t duration_ms)
{
    timer3_counter =
        duration_ms / TIMER_TICK_MS;
    timer3_flag = 0;
}

void timerRun(void)
{
    if (timer1_counter > 0)
    {
        timer1_counter--;

        if (timer1_counter == 0)
            timer1_flag = 1;
    }

    if (timer2_counter > 0)
    {
        timer2_counter--;

        if (timer2_counter == 0)
            timer2_flag = 1;
    }

    if (timer3_counter > 0)
    {
        timer3_counter--;

        if (timer3_counter == 0)
            timer3_flag = 1;
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        button_reading();

        timerRun();
    }
}
