#include "syscall.h"
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int symlink (const char *existing, const char *new)
{
    return vfs_symlink (existing, new);
}
