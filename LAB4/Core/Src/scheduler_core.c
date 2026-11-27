#include "scheduler_internal.h"

/* TV1 so huu bo nho chung cua scheduler. */
sTask SCH_tasks_G[SCH_MAX_TASKS];
volatile uint32_t SCH_tick_G = 0U;
volatile uint8_t SCH_due_hint_G = 0U;
uint8_t SCH_head_G = SCH_NO_TASK;

// Xoa noi dung 1 slot. Chi goi khi da khoa ngat.
static void SCH_ClearSlotLocked(uint8_t slot)
{
    sTask *task = &SCH_tasks_G[slot];
    task->pTask = NULL;
    task->Deadline = 0U;
    task->Period = 0U;
    task->TaskID = SCH_INVALID_TASK_ID;
    task->RunMe = 0U;
    task->Next = SCH_NO_TASK;
    task->State = SCH_SLOT_FREE;
}

/* 1. Khoi tao phan mem; TV3 bat TIM2 sau khi SCH_Init(). */
void SCH_Init(void)
{
    uint32_t previous = SCH_EnterCritical();

    SCH_tick_G = 0U;
    SCH_due_hint_G = 0U;
    SCH_head_G = SCH_NO_TASK;

    for (uint8_t i = 0U; i < SCH_MAX_TASKS; ++i) {
        SCH_ClearSlotLocked(i);
    }

    SCH_ExitCritical(previous);
}

/* 2. Ham goi TRONG TIM2 ISR, 1 lan moi 10 ms.
 * Chi tang tick + kiem tra phan tu dau -> O(1), khong duyet mang.
 * Task den han duoc DISPATCHER lay ra trong main, khong chay trong ISR.
 */
void SCH_Update(void)
{
    SCH_tick_G++;

    if (SCH_head_G != SCH_NO_TASK) {
        const sTask *head = &SCH_tasks_G[SCH_head_G];
        if (SCH_TimeDue(SCH_tick_G, head->Deadline)) {
            SCH_due_hint_G = 1U;
        }
    }
}

uint32_t SCH_GetTick(void)
{
    /* Cortex-M3: aligned uint32_t read la atomic; dung lock de ro ownership. */
    uint32_t previous = SCH_EnterCritical();
    uint32_t now = SCH_tick_G;
    SCH_ExitCritical(previous);
    return now;
}

/* 3. Goi LIEN TUC trong while(1), KHONG goi trong TIM2 ISR.
 * Danh sach duoc TV2 sap theo Deadline. Head = task den han som nhat.
 * Neu cung deadline, thu tu do TV2 chot (de xuat: TaskID tang dan).
 */
void SCH_Dispatch_Tasks(void)
{
    for (;;) { //Vòng lặp vô hạn,thoát bằng return khi k còn task đến hạn
        uint32_t previous = SCH_EnterCritical();//khóa ngắt tạm thời để đọc và cập nhật dữ liệu
        uint8_t slot = SCH_head_G;//Task đầu tiên
        uint32_t now = SCH_tick_G;

        if (slot == SCH_NO_TASK ||    //Danh sách đang rỗng, hoặc Task đầu tiên chưa đến hạn?
            !SCH_TimeDue(now, SCH_tasks_G[slot].Deadline)) {
            SCH_due_hint_G = 0U;
            SCH_ExitCritical(previous);
            return;
        }

        /* Lay task dau ra khoi waiting list. */
        sTask *task = &SCH_tasks_G[slot];
        SCH_head_G = task->Next;
        task->Next = SCH_NO_TASK;
        task->RunMe = 1U;
        task->State = SCH_SLOT_RUNNING;

        /* Ghi lai du lieu vi callback co the Add/Delete task. */
        SCH_TaskFunction callback = task->pTask;
        uint32_t old_deadline = task->Deadline;
        uint32_t period = task->Period;
        uint32_t id = task->TaskID;

        SCH_ExitCritical(previous);

        /* Task CHAY NGOAI ISR va ngoai critical section. */
        if (callback != NULL) {
            callback();
        }

        previous = SCH_EnterCritical();
        task = &SCH_tasks_G[slot];

        if (task->State == SCH_SLOT_CANCELLED) { //Task bị hủy
            /* TV2 da danh dau Delete khi callback dang chay. */
            SCH_ClearSlotLocked(slot);
        } else if (task->State == SCH_SLOT_RUNNING && task->TaskID == id) {
            task->RunMe = 0U;

            if (period == 0U) { //Task one-shot
                /* One-shot: thuc thi xong thi giai phong slot. */
                SCH_ClearSlotLocked(slot);
            } else { //Task định kỳ
                /* Periodic: giu cung TaskID va nhan phase tu deadline cu.
                 * Neu callback bi tre, bo qua cac chu ky da lo, tranh lap vo han.
                 */
                uint32_t next = old_deadline + period;
                now = SCH_tick_G;
                if (SCH_TimeDue(now, next)) {
                    uint32_t skipped = ((uint32_t)(now - next) / period) + 1U;
                    next += skipped * period;
                }
                task->Deadline = next;
                task->State = SCH_SLOT_WAITING;

                /* Helper TV2: chen vao waiting list theo deadline.
                 * Da giu lock, helper KHONG duoc tu bat ngat lai.
                 */
                SCH_InsertSortedLocked(slot);
            }
        }

        SCH_ExitCritical(previous);
    }
}

static void SCH_UpdateDueHintLocked(void)
{
    if (SCH_head_G == SCH_NO_TASK) {
        SCH_due_hint_G = 0U;
        return;
    }

    uint32_t now = SCH_tick_G;
    uint32_t deadline =
        SCH_tasks_G[SCH_head_G].Deadline;

    SCH_due_hint_G = SCH_TimeDue(now, deadline);
}

uint32_t SCH_Add_Task(
    void (*pFunction)(void),
    uint32_t DELAY,
    uint32_t PERIOD
) {
    if (pFunction == NULL) return SCH_INVALID_TASK_ID;
    uint32_t previous = SCH_EnterCritical();

    // Tìm slot trống trong mảng
    uint8_t slot = SCH_NO_TASK;
    for (uint8_t i = 0U; i < SCH_MAX_TASKS; i++){
    	if (SCH_tasks_G[i].State == SCH_SLOT_FREE){
    		slot = i;
    		break;
    	}
    }

    // Không còn slot trống
    if (slot == SCH_NO_TASK){
    	SCH_ExitCritical(previous);
    	return SCH_INVALID_TASK_ID;
    }

    // Tạo taskID mới
    static uint32_t nextTaskID = 1U;
    uint32_t newID = SCH_INVALID_TASK_ID;

    // Xử lí id tràn
    for (uint32_t attempt = 0U; attempt <= SCH_MAX_TASKS; attempt++) {

        uint32_t candidate = nextTaskID++;

        if (nextTaskID == SCH_INVALID_TASK_ID) nextTaskID = 1U;
        if (candidate == SCH_INVALID_TASK_ID) continue;

        uint8_t exists = 0U;

        for (uint8_t i = 0U; i < SCH_MAX_TASKS; i++) {
            if (SCH_tasks_G[i].State != SCH_SLOT_FREE &&
                SCH_tasks_G[i].TaskID == candidate) {
                exists = 1U;
                break;
            }
        }

        if (!exists) {
            newID = candidate;
            break;
        }
    }

    if (newID == SCH_INVALID_TASK_ID) {
        SCH_ExitCritical(previous);
        return SCH_INVALID_TASK_ID;
    }

    // Khởi tạo task
    sTask *task = &SCH_tasks_G[slot];

    task->pTask = pFunction;
    task->Deadline = SCH_tick_G + DELAY;
    task->Period = PERIOD;
    task->TaskID = newID;
    task->RunMe = 0U;
    task->Next = SCH_NO_TASK;
    task->State = SCH_SLOT_WAITING;

    // Chèn vào danh sách sắp xếp theo deadline
    SCH_InsertSortedLocked(slot);

    // Cập nhật cờ báo task đầu tiên đến hạn
    SCH_UpdateDueHintLocked();

    SCH_ExitCritical(previous);

    return newID;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
	uint32_t previous = SCH_EnterCritical();

	// Tìm task theo taskID
    for (uint8_t i = 0; i < SCH_MAX_TASKS; i++) {
        sTask *task = &SCH_tasks_G[i];
        if (task->TaskID != taskID) continue;

        // Trường hợp task đang chờ
        if (task->State == SCH_SLOT_WAITING){
        	uint8_t *link = &SCH_head_G;

        	// Tìm vị trí task trong danh sách liên kết
        	while (*link != SCH_NO_TASK && *link != i){
        		link = &SCH_tasks_G[*link].Next;
        	}

        	if (*link == i){
        		*link = task->Next;

        	    task->pTask = NULL;
        	    task->Deadline = 0U;
        	    task->Period = 0U;
        	    task->TaskID = SCH_INVALID_TASK_ID;
        	    task->RunMe = 0U;
        	    task->Next = SCH_NO_TASK;
        	    task->State = SCH_SLOT_FREE;

        	    SCH_UpdateDueHintLocked();
                SCH_ExitCritical(previous);
                return 1U;
        	}

        // Trường hợp task đang chạy
        } else if (task->State == SCH_SLOT_RUNNING){
        	task->State = SCH_SLOT_CANCELLED; // Đánh dấu hủy

        	SCH_UpdateDueHintLocked();
        	SCH_ExitCritical(previous);
        	return 1U;
        }
        SCH_UpdateDueHintLocked();
        SCH_ExitCritical(previous);
        return 0U;
    }
    SCH_UpdateDueHintLocked();
    SCH_ExitCritical(previous);
    return 0U;
}

void SCH_InsertSortedLocked(uint8_t slot){
	if (slot >= SCH_MAX_TASKS) return;

	sTask *newTask = &SCH_tasks_G[slot];

    if (newTask->State != SCH_SLOT_WAITING) return;

    uint8_t *link = &SCH_head_G;
    while (*link != SCH_NO_TASK) {

        sTask *current = &SCH_tasks_G[*link];

        // Deadline sớm hơn thì dừng lại
        if (SCH_TimeBefore(newTask->Deadline, current->Deadline)) {
            break;
        }

        // Cùng Deadline: ưu tiên TaskID nhỏ hơn
        if (newTask->Deadline == current->Deadline &&
            newTask->TaskID < current->TaskID) {
            break;
        }

        // Đi đến task tiếp theo
        link = &current->Next;
    }

    // Chèn task vào vị trí tìm được
    newTask->Next = *link;
    *link = slot;
}
