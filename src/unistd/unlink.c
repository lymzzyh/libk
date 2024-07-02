#include "syscall.h"
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int unlink (const char *path)
{
    return vfs_unlink (path);
}
