#include "syscall.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <vfs_internal.h>

int remove (const char *path)
{
    int r = vfs_unlink (path);
    if (r == -EISDIR)
        r = vfs_rmdir (path);
    return r;
}
