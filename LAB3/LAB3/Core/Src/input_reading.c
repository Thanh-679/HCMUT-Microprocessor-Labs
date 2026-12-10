#include "main.h"
#include "input_reading.h"


//timer interrupt duration is 10ms, so to pass 1 second,
//we need to jump to the interrupt service routine 100 time
#define DURATION_FOR_AUTO_INCREASING 100
#define BUTTON_IS_PRESSED GPIO_PIN_RESET
#define BUTTON_IS_RELEASED GPIO_PIN_SET

//the buffer that the final result is stored after
//debouncing
static volatile GPIO_PinState buttonBuffer[Bi_OF_BUTTONS];

//we define two buffers for debouncing
static GPIO_PinState debounceButtonBuffer1[Bi_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer2[Bi_OF_BUTTONS];

//we define a flag for a button pressed more than 1 second.
static volatile uint8_t flagForButtonPress1s[Bi_OF_BUTTONS];

//we define counter for automatically increasing the value
//after the button is pressed more than 1 second.
static volatile uint16_t counterForButtonPress1s[Bi_OF_BUTTONS];

//ham de kich hoat 3 nut bam thay vi 1
static GPIO_PinState read_raw_button(uint8_t index){
	switch(index){
	case 0: return HAL_GPIO_ReadPin(B1_GPIO_Port,B1_Pin);
	case 1: return HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin);
	case 2: return HAL_GPIO_ReadPin(B3_GPIO_Port,B3_Pin);
	default:
	    return BUTTON_IS_RELEASED;
	}
}
void button_reading(void){
	for(uint8_t i = 0; i < Bi_OF_BUTTONS; i ++){
		debounceButtonBuffer2[i] =debounceButtonBuffer1[i];
		debounceButtonBuffer1[i] = read_raw_button(i); //doc nut bam duoc chon
		if(debounceButtonBuffer1[i] == debounceButtonBuffer2[i]){
			buttonBuffer[i] = debounceButtonBuffer1[i];}
		if(buttonBuffer[i] == BUTTON_IS_PRESSED){
			//if a button is pressed, we start counting
			if(counterForButtonPress1s[i] <DURATION_FOR_AUTO_INCREASING){
				counterForButtonPress1s[i]++;
			} else {
				//the flag is turned on when 1 second has passed
				//since the button is pressed.
				flagForButtonPress1s[i] = 1;
				}
		} else {
			counterForButtonPress1s[i] = 0;
			flagForButtonPress1s[i] = 0;
			}
	}
}

//trang thai ban dau cac nut deu khong duoc nhan nen phai reset ve bang 1
void button_init(void)
{
    for (uint8_t i = 0; i < Bi_OF_BUTTONS; i++) {
        buttonBuffer[i] = BUTTON_IS_RELEASED;

        //đặt mẫu chống dội thứ nhất về trạng thái thả.
        debounceButtonBuffer1[i] = BUTTON_IS_RELEASED;
        //đặt mẫu chống dội thứ hai về trạng thái thả.
        debounceButtonBuffer2[i] = BUTTON_IS_RELEASED;
        //đặt bộ đếm thời gian giữ nút về 0.
        counterForButtonPress1s[i] = 0;
        //đặt cờ giữ nút lâu về 0.
        flagForButtonPress1s[i] = 0;
    }
}
unsigned char is_button_pressed(uint8_t index){
	if(index >= Bi_OF_BUTTONS) 	return 0;
	return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}

unsigned char is_button_pressed_1s(unsigned char index){
	if(index >= Bi_OF_BUTTONS) return 0;
	return (flagForButtonPress1s[index] == 1);
}
