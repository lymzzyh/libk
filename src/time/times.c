#include <sys/times.h>
#include <time_internal.h>

clock_t times (struct tms *tms)
{
    return (clock_t)ttosGetSystemTicks ();
}
