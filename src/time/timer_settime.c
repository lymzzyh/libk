#include <limits.h>
#include <stdio.h>
#include <time.h>

int timer_settime (timer_t t, int flags, const struct itimerspec *restrict val,
                   struct itimerspec *restrict old)
{
    printf ("%s unimplement!!!\n", __func__);
    return -1;
}
