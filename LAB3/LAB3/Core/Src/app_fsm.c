/*
 * app_fsm.c
 *
 *  Created on: Oct 30, 2026
 *      Author: Admin
 */
#include "app_fsm.h"

// Trang thai hien tai
static ModeState current_mode = MODE_1;

// Ham khoi tao
void app_fsm_init(void)
{
    current_mode = MODE_1;
}

// Ham xu ly FSM
void app_fsm_run(uint8_t button1_event)
{
    // Neu khong co su kien nhan nut
    if(button1_event == 0)
    {
        return;
    }

    // Neu co su kien nhan nut 1
    switch(current_mode)
    {
        case MODE_1:
            current_mode = MODE_2;
            break;

        case MODE_2:
            current_mode = MODE_3;
            break;

        case MODE_3:
            current_mode = MODE_4;
            break;

        case MODE_4:
            current_mode = MODE_1;
            break;

        default:
            current_mode = MODE_1;
            break;
    }
}

// Ham tra ve mode hien tai
ModeState get_current_mode(void)
{
    return current_mode;
}

