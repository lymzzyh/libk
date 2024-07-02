#include <errno.h>
#include <time.h>
#include <time_internal.h>

int __clock_nanosleep (clockid_t clk, int flags, const struct timespec *req,
                       struct timespec *rem)
{
    return kernel_clock_nanosleep (clk, flags, req, rem);
}

weak_alias (__clock_nanosleep, clock_nanosleep);
