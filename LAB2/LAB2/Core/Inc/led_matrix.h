#ifndef LED_MATRIX_H
#define LED_MATRIX_H

#include <stdint.h>

#define MAX_LED_MATRIX 8

extern uint8_t matrix_buffer[MAX_LED_MATRIX];

void updateLEDMatrix(int index);
void shiftMatrixLeft(void);

#endif
