#include "schedlab_queue.h"

void queue_init(task_queue_t *q)
{
    q->size = 0;
}

void queue_push(task_queue_t *q, sched_task_t *t)
{
    if (q->size < 32)
        q->tasks[q->size++] = t;
}

sched_task_t *queue_pop(task_queue_t *q)
{
    if (q->size == 0)
        return 0;

    sched_task_t *t = q->tasks[0];

    for (int i = 1; i < q->size; i++)
        q->tasks[i - 1] = q->tasks[i];

    q->size--;
    return t;
}

int queue_is_empty(task_queue_t *q)
{
    return (q->size == 0);
}
