#include "dacai_task.h"
#include "driver/dacai_main.h"

#define DACAI_TASK_STACK_SIZE 4096
#define DACAI_TASK_PRIORITY   5

static TaskHandle_t dacai_task_handle;

TaskHandle_t dacai_task_init(void)
{
    if (dacai_task_handle != NULL) {
        return dacai_task_handle;
    }

    if (xTaskCreate(dacai_task_entry,
                    "dacai_task",
                    DACAI_TASK_STACK_SIZE,
                    NULL,
                    DACAI_TASK_PRIORITY,
                    &dacai_task_handle) != pdPASS) {
        dacai_task_handle = NULL;
    }

    return dacai_task_handle;
}
