#ifndef INC_INPUT_PROCESSING_H_
#define INC_INPUT_PROCESSING_H_
#include <stdint.h>
void input_processing_init(void);
uint8_t button_take_press(uint8_t index);
void fsm_for_input_processing(void);
#endif /* INC_INPUT_PROCESSING_H_ */
