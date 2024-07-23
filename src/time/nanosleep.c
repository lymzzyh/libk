#include <time.h>
#include <time_internal.h>

int nanosleep (const struct timespec64 *req, struct timespec64 *rem)
{
    return kernel_nanosleep (req, rem);
}
