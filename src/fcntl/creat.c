#include <fcntl.h>
#include <vfs_internal.h>

int creat (const char *filename, mode_t mode)
{
    return vfs_open (filename, O_CREAT | O_WRONLY | O_TRUNC, mode);
}

weak_alias (creat, creat64);
