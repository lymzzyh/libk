#include <errno.h>
#include <time.h>
#include <time_internal.h>

int clock_settime (clockid_t clk, const struct timespec64 *ts)
{
    return kernel_clock_settime (clk, ts);
}
