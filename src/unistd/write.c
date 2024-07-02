#include "syscall.h"
#include <unistd.h>
#include <vfs_internal.h>

ssize_t write (int fd, const void *buf, size_t count)
{
    return vfs_write (fd, buf, count);
}
