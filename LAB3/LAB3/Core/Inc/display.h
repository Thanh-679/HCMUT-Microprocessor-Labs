#include <stdint.h>
void Display_SetValues(uint8_t mode, uint8_t time1, uint8_t time2);
void Traffic_SetBlink(uint8_t mode, uint8_t on);
void Traffic_Blink_2Hz(uint8_t mode);
void Traffic_Blink_Reset(uint8_t mode);
void display_7seg_led_A(uint8_t num);
void update7SEG(uint8_t index);
void display_7seg_led_B(uint8_t num);
