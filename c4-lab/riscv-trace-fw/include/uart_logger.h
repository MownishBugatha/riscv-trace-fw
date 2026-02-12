#pragma once
#include <stdint.h>

void uart_init(void);
void uart_log_info(const char *msg);
void uart_log_trace(uint32_t ts,
                    uint16_t eid,
                    uint16_t tid,
                    uint32_t payload);

