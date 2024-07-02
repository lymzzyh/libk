#include "syscall.h"
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int access (const char *filename, int amode)
{
    return vfs_access (filename, amode);
}
