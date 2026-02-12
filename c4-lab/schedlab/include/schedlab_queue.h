#ifndef SCHEDLAB_QUEUE_H
#define SCHEDLAB_QUEUE_H

#include "schedlab_task.h"

/* Simple task queue for READY/SLEEP lists */
typedef struct {
    sched_task_t *tasks[32];
    int size;
} task_queue_t;

void queue_init(task_queue_t *q);

void queue_push(task_queue_t *q, sched_task_t *t);

sched_task_t *queue_pop(task_queue_t *q);

int queue_is_empty(task_queue_t *q);

#endif
