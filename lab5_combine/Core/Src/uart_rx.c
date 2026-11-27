#include "uart_rx.h"

extern UART_HandleTypeDef huart2;

/* Ngắt đặt 1, main xóa. */
volatile uint8_t buffer_flag = 0U;

static uint8_t rx_buffer[MAX_BUFFER_SIZE];
static uint8_t temp = 0;
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;
static volatile uint8_t count = 0;
static volatile uint32_t overflow_count = 0;

void UART_RX_Init(void){
    head = 0;
    tail = 0;
    count = 0;
    overflow_count = 0;
    buffer_flag = 0U;                 /* [THÊM] */
    HAL_UART_Receive_IT(&huart2, &temp, 1);
}


/* Dừng nhận hoặc lỗi thì bật lại, gọi trong while */
void UART_RX_Run(void){
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (huart2.RxState == HAL_UART_STATE_READY){
        (void)HAL_UART_Receive_IT(&huart2, &temp, 1);
    }

    __set_PRIMASK(primask);
}


/* Callback nhan duoc 1 byte UART */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
    if (huart->Instance == USART2){
        if (count < MAX_BUFFER_SIZE){
            rx_buffer[head] = temp;
            head++;

            if (head >= MAX_BUFFER_SIZE) head = 0;
            count++;
        } else overflow_count++;

        buffer_flag = 1U;

        // Khởi động lại ngắt nhận byte tiếp theo
        HAL_UART_Receive_IT(&huart2, &temp, 1);
    }
}


/* Khi lỗi (ví dụ overrun) làm HAL dừng nhận thì bật lại ngay. */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
    if ((huart->Instance == USART2) &&
        (huart->RxState == HAL_UART_STATE_READY)){
        (void)HAL_UART_Receive_IT(&huart2, &temp, 1);
    }
}


/* Lay 1 byte tu buffer */
uint8_t UART_RX_GetByte(uint8_t *data){
    uint8_t available = 0;

    uint32_t primask = __get_PRIMASK(); // tạm khóa ngắt tránh tranh chấp callback
    __disable_irq();

    if (count > 0){
        *data = rx_buffer[tail];
        tail++;

        if (tail >= MAX_BUFFER_SIZE) tail = 0;

        count--;
        available = 1;
    }

    __set_PRIMASK(primask);

    return available;
}


// Kiểm tra số byte đang chờ
uint8_t UART_RX_GetCount(void){
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint8_t get_count = count;

    __set_PRIMASK(primask);

    return get_count;
}


// Kiểm tra số byte bị mất do tràn MAX_BUFFER_SIZE
uint32_t UART_RX_GetOverflowCount(void){
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t get_count = overflow_count;

    __set_PRIMASK(primask);

    return get_count;
}
