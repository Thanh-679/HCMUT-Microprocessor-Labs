#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include <stdint.h>

#define COMMAND_NONE  0U
#define COMMAND_RST   1U
#define COMMAND_OK    2U

/* Parser đặt cờ khi nhận xong một lệnh hợp lệ. */
extern uint8_t command_flag;
extern uint8_t command_data;

void command_parser_init(void);
void command_parser_fsm(void);

#endif /* INC_COMMAND_PARSER_H_ */
