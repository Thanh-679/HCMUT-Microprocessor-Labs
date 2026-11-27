#ifndef INC_UART_RX_H_
#define INC_UART_RX_H_

#include "main.h"
#include <stdint.h>

#define MAX_BUFFER_SIZE 30

/* Cờ báo có dữ liệu mới trong buffer  */
extern volatile uint8_t buffer_flag;

void UART_RX_Init(void);
void UART_RX_Run(void);          /* Bật lại ngắt nhận nếu bị dừng. */
uint8_t UART_RX_GetByte(uint8_t *data);
uint8_t UART_RX_GetCount(void);
uint32_t UART_RX_GetOverflowCount(void);

#endif /* INC_UART_RX_H_ */
