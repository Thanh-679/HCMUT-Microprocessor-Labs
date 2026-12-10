/*
 * app_fsm.h
 *
 *  Created on: Oct 30, 2026
 *      Author: Admin
 */
#ifndef APP_FSM_H
#define APP_FSM_H

#include <stdint.h>

// Dinh nghia 4 mode
typedef enum
{
    MODE_1 = 1,
    MODE_2,
    MODE_3,
    MODE_4
} ModeState;

// Khoi tao FSM
void app_fsm_init(void);

// Xu ly FSM
void app_fsm_run(uint8_t button1_event);

// Lay mode hien tai
ModeState get_current_mode(void);

#endif
