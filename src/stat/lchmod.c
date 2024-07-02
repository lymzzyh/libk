#define _GNU_SOURCE
#include <fcntl.h>
#include <sys/stat.h>
#include <vfs_internal.h>

int lchmod (const char *path, mode_t mode)
{
    return vfs_lchmod (path, mode);
}
