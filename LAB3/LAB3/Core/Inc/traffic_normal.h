/*
 * traffic_normal.h
 *
 *  Created on: Oct 30, 2026
 *      Author: Admin
 */
#include <stdint.h>
#ifndef INC_TRAFFIC_NORMAL_H_
#define INC_TRAFFIC_NORMAL_H_

void traffic_normal_start(void);
void traffic_normal_run(void);

uint8_t traffic_normal_get_time_a(void);
uint8_t traffic_normal_get_time_b(void);

#endif /* INC_TRAFFIC_NORMAL_H_ */
