#include "main.h"
#include "input_reading.h"
#include "input_processing.h"

enum ButtonState{BUTTON_RELEASED, BUTTON_PRESSED,BUTTON_PRESSED_MORE_THAN_1_SECOND} ;
static enum ButtonState buttonState[Bi_OF_BUTTONS];
static uint8_t press_event[Bi_OF_BUTTONS];	//dung de luu trang thai can xu ly khi nhan nut

void input_processing_init(void){
	for (uint8_t i =0; i<Bi_OF_BUTTONS; i++) {
		buttonState[i] = 0;
		press_event[i] = 0;
	}
}
uint8_t mode = 1;
void fsm_for_input_processing(void){
	for (uint8_t i = 0;i<Bi_OF_BUTTONS;i++) {
		switch(buttonState[i]){
		case BUTTON_RELEASED:
			if(is_button_pressed(i)){
				buttonState[i] = BUTTON_PRESSED;
				press_event[i] = 1;
				//INCREASE VALUE OF PORT A BY ONE UNIT
				}
			break;
		case BUTTON_PRESSED:
			if(!is_button_pressed(i)){
				buttonState[i] = BUTTON_RELEASED;
			} else {
				if(is_button_pressed_1s(i)){
					buttonState[i] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
				}
			}
			break;
		case BUTTON_PRESSED_MORE_THAN_1_SECOND:
			if(!is_button_pressed(i)){
				buttonState[i] = BUTTON_RELEASED;
			}
			//todo
			break;
		}
	}
}

uint8_t button_take_press(uint8_t index) {
	if (index >= Bi_OF_BUTTONS) {
		return 0;
	}
	uint8_t temp = press_event[index];
	press_event[index] = 0;
	return temp;
}

