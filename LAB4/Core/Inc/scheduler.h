#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

/* Thong nhat toan nhom: moi DELAY/PERIOD la so tick, 1 tick = 10 ms. */
#define SCH_TICK_MS          10U
#define SCH_MAX_TASKS        12U
#define SCH_INVALID_TASK_ID 0U

typedef void (*SCH_TaskFunction)(void);

/* Thanh vien 1 */
void SCH_Init(void); //khoi tao scheduler
void SCH_Update(void);//Tăng bộ đếm tick sau mỗi ngắt TIM2
void SCH_Dispatch_Tasks(void);//Lấy Task đến hạn và thực thi
uint32_t SCH_GetTick(void);//Trả về số tick hiện tại

/* Thanh vien 2: cung prototype, trien khai trong scheduler_manage.c */
uint32_t SCH_Add_Task(SCH_TaskFunction pFunction,
                      uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);

#endif /* SCHEDULER_H */
