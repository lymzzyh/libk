#include "syscall.h"
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>
#include <errno.h>

ssize_t readlink (const char *restrict path, char *restrict buf, size_t bufsize)
{
    char dummy[1];
    if (!bufsize)
    {
        buf     = dummy;
        bufsize = 1;
    }
    int r = vfs_readlink (path, buf, bufsize);
    if(r < 0)
    {
        errno = -r;
        r = -1;
    }
    if (buf == dummy && r > 0)
        r = 0;
    return (r);
}
