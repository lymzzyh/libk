#include <fcntl.h>
#include <sys/stat.h>
#include <vfs_internal.h>

int mkdir (const char *path, mode_t mode)
{
    return vfs_mkdir (path, mode);
}
