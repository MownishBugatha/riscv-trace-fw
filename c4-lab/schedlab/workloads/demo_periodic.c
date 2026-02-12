#include <stdio.h>
#include "schedlab_api.h"

void taskA(void *arg)
{
    printf("Task A running\n");
    schedlab_sleep(5);
}

void taskB(void *arg)
{
    printf("Task B running\n");
    schedlab_sleep(10);
}
