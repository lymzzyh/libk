#include "syscall.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int dup2 (int old, int new)
{
    int r;
    while ((r = vfs_dup2 (old, new)) == -EBUSY)
        ;
    return (r);
}
