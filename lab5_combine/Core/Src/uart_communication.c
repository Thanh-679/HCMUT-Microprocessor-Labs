#include "uart_communication.h"
#include "command_parser.h"  /* Lấy mã COMMAND_RST và COMMAND_OK của TV3. */
#include "software_timer.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* Chuỗi lớn nhất: !ADC= + 10 chữ số + # + \r\n + ký tự kết thúc chuỗi. */
#define UART_COMM_PACKET_CAPACITY 24U

/* Thông báo lỗi đơn giản gửi về Terminal. */
#define UART_COMM_MSG_ERR_ADC "!ERR=ADC#\r\n"
#define UART_COMM_MSG_ERR_FMT "!ERR=FMT#\r\n"

#if (UART_COMM_ACK_TIMEOUT_MS % TIMER_CYCLE) != 0U
#error "Thoi gian ACK phai la boi so cua chu ky timer"
#endif

static UART_HandleTypeDef *s_uart = NULL;
static ADC_HandleTypeDef *s_adc = NULL;
static UART_CommState s_state = UART_COMM_IDLE;
static UART_CommError s_last_error = UART_COMM_ERROR_NOT_INITIALIZED;

/* Giữ nguyên gói đã gửi để khi hết 3 giây không phải đọc lại ADC. */
static uint8_t s_last_packet[UART_COMM_PACKET_CAPACITY];
static uint16_t s_packet_len = 0U;

static uint8_t UART_Comm_ReadADC(uint32_t *value)
{
    HAL_StatusTypeDef poll_result;
    HAL_StatusTypeDef stop_result;

    if (value == NULL) return 0U;
    // khởi động bộ chuyển đổi
    if (HAL_ADC_Start(s_adc) != HAL_OK) return 0U;

    /* Chờ có kết quả chuyển đổi rồi đọc.
     * Dùng được khi bật Continuous Conversion vì có HAL_ADC_Stop bên dưới. */
    poll_result = HAL_ADC_PollForConversion(s_adc, UART_COMM_ADC_TIMEOUT_MS);
    if (poll_result != HAL_OK) {
        (void)HAL_ADC_Stop(s_adc);
        return 0U;
    }
    //giá trị chuyển đổi đọc được ghi vào vào biến mà con trỏ value trỏ tới
    *value = HAL_ADC_GetValue(s_adc);
    stop_result = HAL_ADC_Stop(s_adc);
    return (stop_result == HAL_OK) ? 1U : 0U;
}

/* Gửi thông báo lỗi một lần, không chờ !OK#. */
static void UART_Comm_SendError(const char *message)
{
    (void)HAL_UART_Transmit(s_uart,
                            (uint8_t *)message,
                            (uint16_t)strlen(message),
                            UART_COMM_TX_TIMEOUT_MS);
}

static void UART_Comm_SendSavedPacket(void)
{
    HAL_StatusTypeDef tx_result;

    if (s_packet_len == 0U) {
        s_last_error = UART_COMM_ERROR_FORMAT;
        stopTimer0();
        return;
    }

    /* Gửi nội dung đã lưu; không tạo lại chuỗi và không đọc ADC mới. */
    tx_result = HAL_UART_Transmit(s_uart,
                                  s_last_packet,
                                  s_packet_len,
                                  UART_COMM_TX_TIMEOUT_MS);

    /* Sau MỖI lần truyền, bắt đầu đếm lại 3000 ms
     * Kể cả khi UART báo lỗi, chỉ thử gửi lại sau lần timeout tiếp theo. */
    setTimer0(UART_COMM_ACK_TIMEOUT_MS);
    s_last_error = (tx_result == HAL_OK)
                       ? UART_COMM_ERROR_NONE
                       : UART_COMM_ERROR_UART_TX;
}

void UART_Comm_Init(UART_HandleTypeDef *huart, ADC_HandleTypeDef *hadc)
{
    s_uart = huart;
    s_adc = hadc;
    s_state = UART_COMM_IDLE;
    s_packet_len = 0U;
    stopTimer0();
    s_last_error = ((huart != NULL) && (hadc != NULL))
                       ? UART_COMM_ERROR_NONE
                       : UART_COMM_ERROR_NOT_INITIALIZED;
}

void UART_Comm_OnCommand(uint8_t command_code)
{
    uint32_t adc_value;
    int written;

    if (s_uart == NULL || s_adc == NULL) {
        s_last_error = UART_COMM_ERROR_NOT_INITIALIZED;
        return;
    }

    if (command_code == COMMAND_OK) {
        if (s_state == UART_COMM_WAIT_OK) {
            /* Đã nhận xác nhận từ Terminal: dừng đếm, kết thúc. */
            stopTimer0();
            s_state = UART_COMM_IDLE;
            s_packet_len = 0U;
            s_last_error = UART_COMM_ERROR_NONE;
        }
        return;
    }

    if (command_code != COMMAND_RST || s_state != UART_COMM_IDLE) {
        /* Bỏ qua lệnh lạ hoặc RST mới khi vẫn đang chờ ACK gói trước. */
        return;
    }

    /* Mỗi lệnh RST hợp lệ chỉ lấy ADC đúng một lần. */
    if (UART_Comm_ReadADC(&adc_value) == 0U) {
        s_last_error = UART_COMM_ERROR_ADC;
        UART_Comm_SendError(UART_COMM_MSG_ERR_ADC);
        return;
    }

    written = snprintf((char *)s_last_packet,
                       sizeof(s_last_packet),
                       "!ADC=%lu#\r\n",
                       (unsigned long)adc_value);
    if (written <= 0 || (size_t)written >= sizeof(s_last_packet)) {
        s_packet_len = 0U;
        s_last_error = UART_COMM_ERROR_FORMAT;
        UART_Comm_SendError(UART_COMM_MSG_ERR_FMT);
        return;
    }

    s_packet_len = (uint16_t)written;
    s_state = UART_COMM_WAIT_OK;
    UART_Comm_SendSavedPacket();
}
/* Nhận dữ liệu */
void UART_Comm_Run(void)
{
    if (s_uart == NULL || s_adc == NULL) return;

    if (s_state == UART_COMM_WAIT_OK && timer0_flag == 1U) {
        UART_Comm_SendSavedPacket();
    }
}

/* Xử lý lệnh trước, kiểm tra timeout sau để !OK# đến đúng lúc
 * hết 3 s không gây gửi lại thừa. */
void uart_communication_fsm(void)
{
    if (command_flag == 1U) {
        UART_Comm_OnCommand(command_data);
        command_data = COMMAND_NONE;
        command_flag = 0U;
    }

    UART_Comm_Run();
}

UART_CommState UART_Comm_GetState(void) { return s_state; }
UART_CommError UART_Comm_GetLastError(void) { return s_last_error; }
