/*
 * traffic_normal.c
 *
 *  Created on: Oct 30, 2026
 *      Author: Admin
 */


#include "traffic_normal.h"
#include "main.h"
#include "app_fsm.h"
#include "display.h"
#include "time_setting.h"
#include "timer.h"

typedef enum
{
    PHASE_RG,  // A do, B xanh
    PHASE_RY,  // A do, B vang
    PHASE_GR,  // A xanh, B do
    PHASE_YR   // A vang, B do
} TrafficPhase;

static TrafficPhase phase;

static uint8_t red_time;
static uint8_t amber_time;
static uint8_t green_time;

static uint8_t remain_a;
static uint8_t remain_b;


static uint8_t normal_enabled;

static void enter_phase(TrafficPhase next_phase)
{
    phase = next_phase;

    // Ham nay voi on = 0 se tat ca 6 tin hieu LED
    Traffic_SetBlink(MODE_1, 0U);

    switch (phase)
    {
    case PHASE_RG:
        remain_a = red_time;
        remain_b = green_time;

        HAL_GPIO_WritePin(
            LG1_GPIO_Port, LG1_Pin, GPIO_PIN_SET);

        HAL_GPIO_WritePin(
            LG6_GPIO_Port, LG6_Pin, GPIO_PIN_SET);
        break;

    case PHASE_RY:
        // Dien theo bang: hai bo dem va hai LED can bat
        remain_a = amber_time;
        remain_b = amber_time;

        HAL_GPIO_WritePin(
            LG1_GPIO_Port, LG1_Pin, GPIO_PIN_SET);

        HAL_GPIO_WritePin(
            LG5_GPIO_Port, LG5_Pin, GPIO_PIN_SET);
        break;

    case PHASE_GR:
        // Dien theo bang
        remain_a = green_time;
        remain_b = red_time;

        HAL_GPIO_WritePin(
            LG3_GPIO_Port, LG3_Pin, GPIO_PIN_SET);

        HAL_GPIO_WritePin(
            LG4_GPIO_Port, LG4_Pin, GPIO_PIN_SET);
        break;

    case PHASE_YR:
        // Dien theo bang
        remain_a = amber_time;
        remain_b = amber_time;

        HAL_GPIO_WritePin(
            LG2_GPIO_Port, LG2_Pin, GPIO_PIN_SET);

        HAL_GPIO_WritePin(
            LG4_GPIO_Port, LG4_Pin, GPIO_PIN_SET);
        break;
    }
}

void traffic_normal_start(void)
{
    red_time   = time_setting_get_red_duration();
    amber_time = time_setting_get_amber_duration();
    green_time = time_setting_get_green_duration();

    normal_enabled = 0U;
    remain_a = 0U;
    remain_b = 0U;

    Traffic_SetBlink(MODE_1, 0U);

    // Chu ky doi xung can: do = xanh + vang
    if (green_time == 0U ||
        amber_time == 0U ||
        red_time != green_time + amber_time)
    {
        // Quy uoc cho ban thu: cau hinh khong hop le thi hai duong do
        HAL_GPIO_WritePin(
            LG1_GPIO_Port, LG1_Pin, GPIO_PIN_SET);

        HAL_GPIO_WritePin(
            LG4_GPIO_Port, LG4_Pin, GPIO_PIN_SET);
        return;
    }

    normal_enabled = 1U;

    setTimer3(1000U);

    enter_phase(PHASE_RG);
}


void traffic_normal_run(void)
{
    if (normal_enabled == 0U)
    {
        return;
    }

    if (timer3_flag == 0U)
    {
        return;
    }

    // Nap lai 1000 ms
    setTimer3(1000U);

    // Giam thoi gian con lai
    if (remain_a > 0U)
        remain_a--;

    if (remain_b > 0U)
        remain_b--;

    switch (phase)
    {
        case PHASE_RG:
            if (remain_b == 0U)
                enter_phase(PHASE_RY);
            break;

        case PHASE_RY:
            if (remain_b == 0U)
                enter_phase(PHASE_GR);
            break;

        case PHASE_GR:
            if (remain_a == 0U)
                enter_phase(PHASE_YR);
            break;

        case PHASE_YR:
            if (remain_a == 0U)
                enter_phase(PHASE_RG);
            break;
    }
}


uint8_t traffic_normal_get_time_a(void)
{
    return remain_a;
}

uint8_t traffic_normal_get_time_b(void)
{
    return remain_b;
}
