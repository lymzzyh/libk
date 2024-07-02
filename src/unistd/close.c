#include <errno.h>
#include <unistd.h>
#include <vfs_internal.h>

#include "aio_impl.h"
#include "syscall.h"

static int dummy (int fd)
{
    return fd;
}

weak_alias (dummy, __aio_close);

int close (int fd)
{
    fd    = __aio_close (fd);
    int r = vfs_close (fd);
    if (r == -EINTR)
        r = 0;
    return (r);
}
