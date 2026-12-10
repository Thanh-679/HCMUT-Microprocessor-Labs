/*
 * display.c
 *
 *  Created on: Oct 30, 2026
 *      Author: Admin
 */

#include "main.h"
#include "display.h"
#include "timing_config.h"
#include "timer.h"
#include "app_fsm.h"
static const uint8_t digitCode[10][7] = {
    {0,0,0,0,0,0,1}, // 0
    {1,0,0,1,1,1,1}, // 1
    {0,0,1,0,0,1,0}, // 2
    {0,0,0,0,1,1,0}, // 3
    {1,0,0,1,1,0,0}, // 4
    {0,1,0,0,1,0,0}, // 5
    {0,1,0,0,0,0,0}, // 6
    {0,0,0,1,1,1,1}, // 7
    {0,0,0,0,0,0,0}, // 8
    {0,0,0,0,1,0,0}  // 9
};

uint8_t displayBuffer[4] = {0, 0, 0, 0};

void display_7seg_led_A(uint8_t num){
	if (num > 9) num = 0;

	HAL_GPIO_WritePin(GPIOA, LA0_Pin,
			digitCode[num][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LA1_Pin,
			digitCode[num][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LA2_Pin,
			digitCode[num][2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LA3_Pin,
			digitCode[num][3] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LA4_Pin,
			digitCode[num][4] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LA5_Pin,
			digitCode[num][5] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, LA6_Pin,
			digitCode[num][6] ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void display_7seg_led_B(uint8_t num){
	if (num > 9) num = 0;

	HAL_GPIO_WritePin(GPIOB, LB0_Pin,
			digitCode[num][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, LB1_Pin,
			digitCode[num][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, LB2_Pin,
			digitCode[num][2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, LB3_Pin,
			digitCode[num][3] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, LB4_Pin,
			digitCode[num][4] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, LB5_Pin,
			digitCode[num][5] ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOB, LB6_Pin,
			digitCode[num][6] ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void update7SEG(uint8_t index)
{
    HAL_GPIO_WritePin(GPIOA, ENA_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ENB_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, ENC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, END_Pin, GPIO_PIN_SET);

    switch (index)
    {
        case 0:
            display_7seg_led_A(displayBuffer[0]);
            HAL_GPIO_WritePin(GPIOA, ENA_Pin, GPIO_PIN_RESET);
            break;

        case 1:
            display_7seg_led_A(displayBuffer[1]);
            HAL_GPIO_WritePin(GPIOA, ENC_Pin, GPIO_PIN_RESET);
            break;

        case 2:
            display_7seg_led_B(displayBuffer[2]);
            HAL_GPIO_WritePin(GPIOB, ENB_Pin, GPIO_PIN_RESET);
            break;

        case 3:
            display_7seg_led_B(displayBuffer[3]);
            HAL_GPIO_WritePin(GPIOB, END_Pin, GPIO_PIN_RESET);
            break;

        default:
            break;
    }
}

void Display_SetValues(uint8_t mode, uint8_t time1, uint8_t time2){
    if (time1 > 99) time1 = 99;
    if (time2 > 99) time2 = 99;

    if (mode == 1){
        displayBuffer[0] = time1 / 10;
        displayBuffer[1] = time1 % 10;

        displayBuffer[2] = time2 / 10;
        displayBuffer[3] = time2 % 10;

    } else {
        displayBuffer[0] = time1 / 10;
        displayBuffer[1] = time1 % 10;

        displayBuffer[2] = mode / 10;
        displayBuffer[3] = mode % 10;
    }
}

void Traffic_SetBlink(uint8_t mode, uint8_t on)
{
	HAL_GPIO_WritePin(LG1_GPIO_Port, LG1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LG2_GPIO_Port, LG2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LG3_GPIO_Port, LG3_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LG4_GPIO_Port, LG4_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LG5_GPIO_Port, LG5_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LG6_GPIO_Port, LG6_Pin, GPIO_PIN_RESET);

    if (!on) return;

    switch (mode){
        case 2:
        	HAL_GPIO_TogglePin(GPIOA, LG1_Pin);
			HAL_GPIO_TogglePin(GPIOB, LG4_Pin);
            break;

        case 3:
        	HAL_GPIO_TogglePin(GPIOA, LG2_Pin);
        	HAL_GPIO_TogglePin(GPIOB, LG5_Pin);
            break;

        case 4:
        	HAL_GPIO_TogglePin(GPIOA, LG3_Pin);
        	HAL_GPIO_TogglePin(GPIOB, LG6_Pin);
            break;

        default:
            break;
    }
}


static uint8_t blinkState = 0U;


// Khoi dong lai khi chuyen sang Mode chinh
void Traffic_Blink_Reset(uint8_t mode)
{
    blinkState = 0U;

    Traffic_SetBlink(mode, 0U);

    setTimer1(LED_TOGGLE_MS);
}

void Traffic_Blink_2Hz(uint8_t mode)
{
    if (timer1_flag == 1U)
    {
        // Nap lai 250 ms cho lan nhap nhay tiep theo
        setTimer1(LED_TOGGLE_MS);

        // Dao trang thai ON/OFF
        blinkState = !blinkState;

        if (mode == MODE_2)
        {
            Traffic_SetBlink(MODE_2, blinkState);
        }
        else if (mode == MODE_3)
        {
            Traffic_SetBlink(MODE_3, blinkState);
        }
        else if (mode == MODE_4)
        {
            Traffic_SetBlink(MODE_4, blinkState);
        }
    }
}




