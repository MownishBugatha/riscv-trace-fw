#include <stdint.h>
#pragma once

void rtos_start(void);
void rtos_task_switch(uint16_t next_task);
