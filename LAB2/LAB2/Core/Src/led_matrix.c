#include "led_matrix.h"
#include "main.h"

/* Moi byte luu mot cot; bit 0 la hang tren cung. */
uint8_t matrix_buffer[MAX_LED_MATRIX] = {
    0xE0, 0xF8, 0x3E, 0x23,
    0x23, 0x3E, 0xF8, 0xE0
};

void updateLEDMatrix(int index)
{
    static const uint16_t column_pin[MAX_LED_MATRIX] = {
        ENM0_Pin, ENM1_Pin, ENM2_Pin, ENM3_Pin,
        ENM4_Pin, ENM5_Pin, ENM6_Pin, ENM7_Pin
    };

    /* Tat hang cu truoc khi doi du lieu. */
    HAL_GPIO_WritePin(
        GPIOB,
        ROW0_Pin | ROW1_Pin | ROW2_Pin | ROW3_Pin |
        ROW4_Pin | ROW5_Pin | ROW6_Pin | ROW7_Pin,
        GPIO_PIN_RESET
    );

    /* Tat tat ca cac cot. */
    HAL_GPIO_WritePin(
        GPIOA,
        ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin |
        ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin,
        GPIO_PIN_RESET
    );

    /* Chon cac cot can sang tren hang index. */
    for (int column = 0; column < MAX_LED_MATRIX; column++) {
        if ((matrix_buffer[column] & (1U << index)) != 0) {
            HAL_GPIO_WritePin(
                GPIOA,
                column_pin[column],
                GPIO_PIN_SET
            );
        }
    }

    /* Bat hang dang quet. */
    switch (index) {
        case 0:
            HAL_GPIO_WritePin(
                ROW0_GPIO_Port, ROW0_Pin, GPIO_PIN_SET
            );
            break;

        case 1:
            HAL_GPIO_WritePin(
                ROW1_GPIO_Port, ROW1_Pin, GPIO_PIN_SET
            );
            break;

        case 2:
            HAL_GPIO_WritePin(
                ROW2_GPIO_Port, ROW2_Pin, GPIO_PIN_SET
            );
            break;

        case 3:
            HAL_GPIO_WritePin(
                ROW3_GPIO_Port, ROW3_Pin, GPIO_PIN_SET
            );
            break;

        case 4:
            HAL_GPIO_WritePin(
                ROW4_GPIO_Port, ROW4_Pin, GPIO_PIN_SET
            );
            break;

        case 5:
            HAL_GPIO_WritePin(
                ROW5_GPIO_Port, ROW5_Pin, GPIO_PIN_SET
            );
            break;

        case 6:
            HAL_GPIO_WritePin(
                ROW6_GPIO_Port, ROW6_Pin, GPIO_PIN_SET
            );
            break;

        case 7:
            HAL_GPIO_WritePin(
                ROW7_GPIO_Port, ROW7_Pin, GPIO_PIN_SET
            );
            break;
    }
}

void shiftMatrixLeft(void)
{
    uint8_t first_column = matrix_buffer[0];

    for (int column = 0; column < MAX_LED_MATRIX - 1; column++) {
        matrix_buffer[column] = matrix_buffer[column + 1];
    }

    matrix_buffer[MAX_LED_MATRIX - 1] = first_column;
}
