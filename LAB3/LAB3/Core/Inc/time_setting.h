/*
 * time_setting.h
 *
 *  Created on: Oct 29, 2026
 *      Author: Admin
 */

#ifndef INC_TIME_SETTING_H_
#define INC_TIME_SETTING_H_
#include <stdint.h>
void time_setting_enter_mode(uint8_t mode);
uint8_t time_setting_get_edit_value(void);
uint8_t time_setting_get_red_duration(void);
uint8_t time_setting_get_amber_duration(void);
uint8_t time_setting_get_green_duration(void);
void time_setting_run(uint8_t mode, uint8_t increase_event, uint8_t confirm_event);
#endif /* INC_TIME_SETTING_H_ */
