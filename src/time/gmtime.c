#include "time_impl.h"
#include <errno.h>

const char __utc[] = "UTC";

struct tm *gmtime (const time_t *t)
{
    static struct tm tm;
    return __gmtime_r (t, &tm);
}
