#ifndef SCHEDULER_INTERNAL_H
#define SCHEDULER_INTERNAL_H

// File NOI BO dung chung cho TV1 va TV2: chot truoc khi code song song.
#include "scheduler.h"
#include <stddef.h>
#include <stdint.h>

#define SCH_NO_TASK 0xFFU

typedef enum {
    SCH_SLOT_FREE = 0,
    SCH_SLOT_WAITING,   // Dang nam trong danh sach theo Deadline
    SCH_SLOT_RUNNING,   // Callback dang chay trong main
    SCH_SLOT_CANCELLED  // Da Delete trong luc callback chay
} SCH_SlotState;

typedef struct {
    SCH_TaskFunction pTask;  // Con tro ham task
    uint32_t Deadline;       // Tick TUYET DOI tiep theo, KHONG phai delay
    uint32_t Period;         // Chu ky, don vi tick; 0 = one-shot
    uint32_t TaskID;         // ID on dinh qua cac chu ky
    uint8_t RunMe;           // 1 khi callback dang duoc dispatch
    uint8_t Next;            // Chi so task ke tiep; 0xFF = cuoi
    SCH_SlotState State;
} sTask; ////////////// Phần này sễ là đặc điểm của 1 task

extern sTask SCH_tasks_G[SCH_MAX_TASKS]; //Mảng lưu trữ các task
extern volatile uint32_t SCH_tick_G;
extern volatile uint8_t SCH_due_hint_G;
extern uint8_t SCH_head_G;

// So sanh deadline an toan khi tick uint32_t tran (khoang cach < 2^31).
static inline uint8_t SCH_TimeDue(uint32_t now, uint32_t deadline) /// kiểm tra task đã đến hạn hay chưa
{
    return ((int32_t)(now - deadline) >= 0) ? 1U : 0U;
}
static inline uint8_t SCH_TimeBefore(uint32_t a, uint32_t b) // Kiểm tra thời điểm a có xảy ra trước B không(ví dụ task A chạy 500ms, task B là 1000ms thì task A xết trước B)
{
    return ((int32_t)(a - b) < 0) ? 1U : 0U;
}

/* TAT NGAT CHI trong doan thao tac danh sach, khong bao gio quanh callback. */
#ifdef SCH_HOST_TEST
static inline uint32_t SCH_EnterCritical(void) { return 0U; }
static inline void SCH_ExitCritical(uint32_t previous) { (void)previous; }
#else
/* STM32CubeIDE HAL cung cap __get_PRIMASK, __disable_irq, __enable_irq. */
#include "stm32f1xx_hal.h"
static inline uint32_t SCH_EnterCritical(void)
{
    uint32_t previous = __get_PRIMASK();
    __disable_irq();
    return previous;
}
static inline void SCH_ExitCritical(uint32_t previous)
{
    if (previous == 0U) {
        __enable_irq();
    }
}
#endif

// TV2 implement. Caller PHAI giu critical section truoc khi goi.
void SCH_InsertSortedLocked(uint8_t slot);

#endif // SCHEDULER_INTERNAL_H
