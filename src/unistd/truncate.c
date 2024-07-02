#include "syscall.h"
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int truncate (const char *path, off_t length)
{
    int ret = -ENOENT;
    int fd  = open (path, O_RDWR);
    if (fd >= 0)
    {
        ret = vfs_ftruncate (fd, length);
        close (fd);
    }
    return ret;
}

weak_alias (truncate, truncate64);
