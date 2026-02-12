#include "schedlab_api.h"
#include "schedlab_sched.h"
#include "schedlab_trace.h"

extern uint64_t timer_now(void);

static sched_task_t *current_task = 0;

/* Yield API */
void schedlab_yield(void)
{
    if (!current_task) return;

    trace_log(EVT_TASK_YIELD, current_task->id, 0);

    current_task->state = TASK_READY;
}

/* Sleep API */
void schedlab_sleep(uint64_t ticks)
{
    if (!current_task) return;

    current_task->state = TASK_SLEEPING;
    current_task->wakeup_time = timer_now() + ticks;

    trace_log(EVT_TASK_SLEEP, current_task->id, ticks);
}

/* Main Scheduler Loop */
void schedlab_start(void)
{
    int count;
    sched_task_t *tasks = schedlab_tasks(&count);

    while (1)
    {
        uint64_t now = timer_now();

        /* Wake sleeping tasks */
        for (int i = 0; i < count; i++)
        {
            if (tasks[i].state == TASK_SLEEPING &&
                tasks[i].wakeup_time <= now)
            {
                tasks[i].state = TASK_READY;
                trace_log(EVT_TASK_WAKE, tasks[i].id, 0);
            }
        }

        sched_policy_t *policy = schedlab_get_policy();
        if (!policy) break;

        sched_task_t *next =
            policy->pick_next(tasks, count);

        if (!next)
            break;

        current_task = next;

        trace_log(EVT_TASK_SWITCH_IN, next->id, 0);

        next->state = TASK_RUNNING;
        next->last_start = timer_now();

        /* Cooperative execution */
        next->entry(next->arg);

        next->total_exec += timer_now() - next->last_start;

        trace_log(EVT_TASK_SWITCH_OUT, next->id, 0);

        if (next->state == TASK_RUNNING)
            next->state = TASK_READY;
    }

    trace_dump();
}
