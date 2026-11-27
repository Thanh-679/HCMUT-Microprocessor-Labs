#include "software_timer.h"
#include "stm32f1xx_hal.h"
volatile uint32_t timer0_counter = 0U;
volatile uint8_t timer0_flag = 0U;

void setTimer0(uint32_t duration)
{
    timer0_counter = duration / TIMER_CYCLE;

    /* Xóa cờ để bắt đầu một chu kỳ chờ mới. */
    timer0_flag = 0U;
}

void stopTimer0(void)
{
    /*dừng chờ khi Terminal xác nhận OK. */
    timer0_counter = 0U;
    timer0_flag = 0U;
}

void timer_run(void)
{
    /* Được gọi trong ngắt TIM2 mỗi 10 ms; chỉ cập nhật bộ đếm và cờ. */
    if (timer0_counter > 0U)
    {
        timer0_counter--;
        if (timer0_counter == 0U)
        {
            timer0_flag = 1U;
        }
    }
}
