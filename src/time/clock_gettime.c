#include <time.h>
#include <time_internal.h>

int __clock_gettime (clockid_t clk, struct timespec *ts)
{
    int ret;
    struct timespec64 tp;

    ret = kernel_clock_gettime64(clk, &tp);
    if (ts)
    {
        ts->tv_sec = tp.tv_sec;
        ts->tv_nsec = tp.tv_nsec;
    }

    return ret;
}

weak_alias (__clock_gettime, clock_gettime);
