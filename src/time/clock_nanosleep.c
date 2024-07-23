#include <errno.h>
#include <time.h>
#include <time_internal.h>

int __clock_nanosleep (clockid_t clk, int flags, const struct timespec64 *req,
                       struct timespec64 *rem)
{
    return kernel_clock_nanosleep (clk, flags, req, rem);
}

weak_alias (__clock_nanosleep, clock_nanosleep);
