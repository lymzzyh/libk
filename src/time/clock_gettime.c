#include <time.h>
#include <time_internal.h>

int __clock_gettime (clockid_t clk, struct timespec64 *ts)
{
    int ret;

    ret = kernel_clock_gettime64 (clk, ts);

    return ret;
}

weak_alias (__clock_gettime, clock_gettime);
