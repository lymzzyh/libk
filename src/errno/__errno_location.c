#include <errno.h>

int *ttos_task_errno (void);

int *__errno_location (void)
{
    return ttos_task_errno();
}

weak_alias (__errno_location, ___errno_location);

