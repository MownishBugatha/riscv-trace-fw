/**
 * @file trace_packet.h
 * @brief Trace packet structure
 */

#pragma once
#include <stdint.h>

typedef struct
{
    uint32_t timestamp;
    uint16_t event_id;
    uint16_t task_id;
    uint32_t payload;
    uint16_t crc;

} __attribute__((packed)) trace_packet_t;
