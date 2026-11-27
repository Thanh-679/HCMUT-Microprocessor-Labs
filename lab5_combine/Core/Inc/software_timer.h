#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

/* Chu kỳ ngắt TIM2: 10 ms, giống Exercise 6 của Lab 2. */
#define TIMER_CYCLE 10U

/* Hai biến dùng đúng kiểu counter + flag của Lab 2.
 * volatile vì bộ đếm và cờ được thay đổi trong ngắt TIM2. */
extern volatile uint32_t timer0_counter;
extern volatile uint8_t timer0_flag;

/* Đặt thời gian cho timer bằng mili giây và xóa cờ hết hạn. */
void setTimer0(uint32_t duration);

/* Dừng timer và xóa cờ khi đã nhận ACK. */
void stopTimer0(void);

/* Chỉ gọi trong callback ngắt TIM2 mỗi 10 ms. */
void timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
