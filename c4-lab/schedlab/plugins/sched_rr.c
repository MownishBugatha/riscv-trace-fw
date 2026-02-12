#include "schedlab_sched.h"

sched_task_t *sched_rr_pick_next(sched_task_t *tasks, int count)
{
    static int idx = 0;

    for (int i = 0; i < count; i++)
    {
        idx = (idx + 1) % count;

        if (tasks[idx].state == TASK_READY)
            return &tasks[idx];
    }

    return 0;
}

sched_policy_t rr_policy = {
    .name = "RoundRobin",
    .pick_next = sched_rr_pick_next,
};
