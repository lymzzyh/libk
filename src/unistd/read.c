#include "syscall.h"
#include <unistd.h>
#include <vfs_internal.h>

ssize_t read (int fd, void *buf, size_t count)
{
    return vfs_read (fd, buf, count);
}
