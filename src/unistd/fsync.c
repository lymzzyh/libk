#include "syscall.h"
#include <unistd.h>
#include <vfs_internal.h>

int fsync (int fd)
{
    return vfs_fsync (fd);
}
