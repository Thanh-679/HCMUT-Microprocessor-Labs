/*
 * time_setting.c
 *
 *  Created on: Oct 29, 2026
 *      Author: Admin
 */
#include "time_setting.h"
#include <stdint.h>

static uint8_t red_duration = 5;
static uint8_t amber_duration = 2;
static uint8_t green_duration = 3;
static uint8_t edit_value;


void time_setting_enter_mode(uint8_t mode)
{
	switch(mode){
	case 2:
		edit_value = red_duration;
		break;
	case 3:
		edit_value = amber_duration;
		break;
	case 4:
		edit_value = green_duration;
		break;
	}
}

void time_setting_run(uint8_t mode, uint8_t increase_event, uint8_t confirm_event){
	if (mode<2 || mode>4) return;
	if (increase_event==1) {
		edit_value++;
		if (edit_value>99) {
			edit_value = 1;
		}
	}
	if (confirm_event==1) {
		switch(mode) {
		case 2:
			red_duration = edit_value;
			break;
		case 3:
			amber_duration = edit_value;
			break;
		case 4:
			green_duration = edit_value;
			break;
		}
	}
}
uint8_t time_setting_get_edit_value(void){
	return edit_value;
}
uint8_t time_setting_get_red_duration(void){
	return red_duration;
}
uint8_t time_setting_get_amber_duration(void){
	return amber_duration;
}
uint8_t time_setting_get_green_duration(void){
	return green_duration;
}
