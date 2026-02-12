#include <stdio.h>
#include "schedlab_api.h"
#include "schedlab_sched.h"

/* External plugin */
extern sched_policy_t rr_policy;

/* Demo tasks */
extern void taskA(void *);
extern void taskB(void *);

int schedlab_init(void)
{
    printf("SchedulerLab v1 Init\n");
    return 0;
}

int main()
{
    schedlab_init();

    schedlab_register_policy(&rr_policy);

    schedlab_task_create("TaskA", taskA, 0, 0);
    schedlab_task_create("TaskB", taskB, 0, 0);

    schedlab_start();
    return 0;
}
