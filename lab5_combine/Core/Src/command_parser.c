#include "command_parser.h"
#include "uart_rx.h"  /* Thành viên 2 cung cấp UART_RX_GetByte() */

/* Các trạng thái để nhận từng ký tự của lệnh */
typedef enum
{
    PARSER_WAIT_START,
    PARSER_AFTER_BANG,

    PARSER_READ_R,
    PARSER_READ_RS,
    PARSER_READ_RST,

    PARSER_READ_O,
    PARSER_READ_OK
} ParserState;

/* Biến dùng chung với Communication FSM */
uint8_t command_flag = 0U;
uint8_t command_data = COMMAND_NONE;

/* Trạng thái hiện tại của Parser FSM */
static ParserState parser_state = PARSER_WAIT_START;


/* Gặp ký tự sai thì bỏ chuỗi đang đọc.
   Nếu ký tự sai lại là '!', bắt đầu đọc lệnh mới từ đó. */
static void parser_restart(uint8_t received_byte)
{
    if (received_byte == '!')
    {
        parser_state = PARSER_AFTER_BANG;
    }
    else
    {
        parser_state = PARSER_WAIT_START;
    }
}


/* Đưa một byte qua FSM */
static void parser_process_byte(uint8_t received_byte)
{
    switch (parser_state)
    {
        case PARSER_WAIT_START:
            if (received_byte == '!')
            {
                parser_state = PARSER_AFTER_BANG;
            }
            break;

        case PARSER_AFTER_BANG:
            if (received_byte == 'R')
            {
                parser_state = PARSER_READ_R;
            }
            else if (received_byte == 'O')
            {
                parser_state = PARSER_READ_O;
            }
            else
            {
                parser_restart(received_byte);
            }
            break;

        case PARSER_READ_R:
            if (received_byte == 'S')
            {
                parser_state = PARSER_READ_RS;
            }
            else
            {
                parser_restart(received_byte);
            }
            break;

        case PARSER_READ_RS:
            if (received_byte == 'T')
            {
                parser_state = PARSER_READ_RST;
            }
            else
            {
                parser_restart(received_byte);
            }
            break;

        case PARSER_READ_RST:
            if (received_byte == '#')
            {
                command_data = COMMAND_RST;
                command_flag = 1U;
                parser_state = PARSER_WAIT_START;
            }
            else
            {
                parser_restart(received_byte);
            }
            break;

        case PARSER_READ_O:
            if (received_byte == 'K')
            {
                parser_state = PARSER_READ_OK;
            }
            else
            {
                parser_restart(received_byte);
            }
            break;

        case PARSER_READ_OK:
            if (received_byte == '#')
            {
                command_data = COMMAND_OK;
                command_flag = 1U;
                parser_state = PARSER_WAIT_START;
            }
            else
            {
                parser_restart(received_byte);
            }
            break;

        default:
            parser_state = PARSER_WAIT_START;
            break;
    }
}


void command_parser_init(void)
{
    parser_state = PARSER_WAIT_START;
    command_flag = 0U;
    command_data = COMMAND_NONE;
}


/* Đọc các byte đang chờ trong buffer.
   Dừng khi đã tìm được một lệnh để tránh ghi đè lệnh chưa được xử lý. */
void command_parser_fsm(void)
{
    uint8_t received_byte;

    while ((command_flag == 0U) &&
           (UART_RX_GetByte(&received_byte) != 0U))
    {
        parser_process_byte(received_byte);
    }
}
