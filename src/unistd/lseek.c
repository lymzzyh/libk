#include "syscall.h"
#include <unistd.h>
#include <vfs_internal.h>

off_t __lseek (int fd, off_t offset, int whence)
{
    return vfs_lseek (fd, offset, whence);
}

weak_alias (__lseek, lseek);
weak_alias (__lseek, lseek64);
