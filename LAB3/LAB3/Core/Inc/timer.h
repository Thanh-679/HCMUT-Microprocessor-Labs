/*
 * timer.h
 *
 *  Created on: Oct 30, 2026
 *      Author: Admin
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#include <stdint.h>

// Cac co bao Software Timer da het thoi gian
extern volatile uint8_t timer1_flag;
extern volatile uint8_t timer2_flag;
extern volatile uint8_t timer3_flag;

// Khoi tao Software Timer
void timer_init(void);

// Dat thoi gian cho tung Software Timer
void setTimer1(uint32_t duration_ms);
void setTimer2(uint32_t duration_ms);
void setTimer3(uint32_t duration_ms);

// Cap nhat bo dem moi tick TIM2
void timerRun(void);

#endif /* INC_TIMER_H_ */
