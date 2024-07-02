#include <errno.h>

int g_errno_val;

int *__errno_location (void)
{
    return &g_errno_val;
}

weak_alias (__errno_location, ___errno_location);
