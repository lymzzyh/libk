#include "syscall.h"
#include <fcntl.h>
#include <unistd.h>
#include <vfs_internal.h>

int link (const char *existing, const char *new)
{
    return vfs_link (existing, new);
}
