#include "syscall.h"
#include <unistd.h>
#include <vfs_internal.h>
int dup (int fd)
{
    return vfs_dup (fd);
}
