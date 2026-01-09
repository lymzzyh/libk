#define _GNU_SOURCE
#include "syscall.h"
#include <dirent.h>
#include <fcntl.h>
#include <stdlib.h>
#include <vfs_internal.h>

#include "__dirent.h"

DIR *opendir (const char *name)
{
    int  fd;
    DIR *dir;

    if ((fd = vfs_open (name, O_RDONLY | O_DIRECTORY | O_CLOEXEC)) < 0)
        return 0;
    if (!(dir = calloc (1, sizeof *dir)))
    {
        vfs_close (fd);
        return 0;
    }
    dir->fd = fd;
    return dir;
}
