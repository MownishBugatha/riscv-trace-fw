#include "schedlab_api.h"
#include "schedlab_config.h"
#include "schedlab_trace.h"

static sched_task_t task_list[SCHEDLAB_MAX_TASKS];
static int task_count = 0;

sched_task_t *schedlab_tasks(int *count)
{
    *count = task_count;
    return task_list;
}

int schedlab_task_create(
    const char *name,
    void (*entry)(void *),
    void *arg,
    void *user_data)
{
    if (task_count >= SCHEDLAB_MAX_TASKS)
        return -1;

    sched_task_t *t = &task_list[task_count];

    t->id = task_count;
    t->name = name;
    t->entry = entry;
    t->arg = arg;
    t->user_data = user_data;

    t->state = TASK_READY;
    t->wakeup_time = 0;

    t->total_exec = 0;
    t->last_start = 0;

    trace_log(EVT_TASK_CREATE, t->id, 0);

    task_count++;
    return t->id;
}
