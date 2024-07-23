#include <time.h>
#include <time_internal.h>

int clock_getres (clockid_t clk, struct timespec64 *ts)
{
    return kernel_clock_getres (clk, ts);
}
