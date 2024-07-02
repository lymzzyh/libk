#include "syscall.h"
#include <fcntl.h>
#include <stdio.h>
#include <vfs_internal.h>

int rename (const char *old, const char *new)
{
    return vfs_rename (old, new);
}
