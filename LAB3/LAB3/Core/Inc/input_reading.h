#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_
#define Bi_OF_BUTTONS 3
#define BTN_PORT GPIOB
void button_reading(void);
void button_init(void);
unsigned char is_button_pressed(unsigned char index);
unsigned char is_button_pressed_1s(unsigned char index);
#endif /* INC_INPUT_READING_H_ */
