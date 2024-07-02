#define _GNU_SOURCE
#include "syscall.h"
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <vfs_internal.h>

int open (const char *filename, int flags, ...)
{
    mode_t mode = 0;

    if ((flags & O_CREAT) || (flags & O_TMPFILE) == O_TMPFILE)
    {
        va_list ap;
        va_start (ap, flags);
        mode = va_arg (ap, mode_t);
        va_end (ap);
    }

    int fd = vfs_open (filename, flags, mode);
    if (fd >= 0 && (flags & O_CLOEXEC))
        vfs_fcntl (fd, F_SETFD, FD_CLOEXEC);
    if (fd < 0)
    {
        errno = -fd;
    }
    return (fd);
}

#undef open64

weak_alias (open, open64);
