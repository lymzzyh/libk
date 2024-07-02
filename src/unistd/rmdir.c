#include "syscall.h"
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int rmdir (const char *path)
{
    return vfs_rmdir (path);
}
