#define _GNU_SOURCE
#include "syscall.h"
#include <fcntl.h>
#include <stdarg.h>
#include <vfs_internal.h>

int openat (int fd, const char *filename, int flags, ...)
{
    mode_t mode = 0;

    if ((flags & O_CREAT) || (flags & O_TMPFILE) == O_TMPFILE)
    {
        va_list ap;
        va_start (ap, flags);
        mode = va_arg (ap, mode_t);
        va_end (ap);
    }

    // return syscall_cp(SYS_openat, fd, filename, flags|O_LARGEFILE, mode);
    return vfs_open (filename, flags | O_LARGEFILE, mode);
}
#undef openat64
weak_alias (openat, openat64);
