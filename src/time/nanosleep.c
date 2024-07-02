#include <time.h>
#include <time_internal.h>

int nanosleep (const struct timespec *req, struct timespec *rem)
{
    return kernel_nanosleep (req, rem);
}
