#ifndef INC_UART_COMMUNICATION_H_
#define INC_UART_COMMUNICATION_H_

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* Chờ ACK 3000 ms = 300 lần ngắt TIM2, mỗi lần 10 ms. */
#define UART_COMM_ACK_TIMEOUT_MS 3000U
#define UART_COMM_ADC_TIMEOUT_MS   10U
#define UART_COMM_TX_TIMEOUT_MS  100U

typedef enum {
    UART_COMM_IDLE = 0,
    UART_COMM_WAIT_OK
} UART_CommState;

typedef enum {
    UART_COMM_ERROR_NONE = 0,
    UART_COMM_ERROR_NOT_INITIALIZED,
    UART_COMM_ERROR_ADC,
    UART_COMM_ERROR_FORMAT,
    UART_COMM_ERROR_UART_TX
} UART_CommError;

/* Khởi tạo TV4 sau khi TV1 đã khởi tạo USART2 và ADC1. */
void UART_Comm_Init(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc);

/* TV3 chuyển mã COMMAND_RST hoặc COMMAND_OK; không chuyển chuỗi. */
void UART_Comm_OnCommand(uint8_t command_code);

/* Kiểm tra timer0_flag và truyền lại khi cần. */
void UART_Comm_Run(void);

/* Hàm FSM gọi trong while(1): nhận lệnh từ parser rồi chạy timeout.*/
void uart_communication_fsm(void);

/* Hàm đọc trạng thái phục vụ kiểm tra và gỡ lỗi. */
UART_CommState UART_Comm_GetState(void);
UART_CommError UART_Comm_GetLastError(void);

#endif /* INC_UART_COMMUNICATION_H_ */
