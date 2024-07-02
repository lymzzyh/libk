#include <sys/stat.h>
#include <vfs_internal.h>

mode_t umask (mode_t mode)
{
    return vfs_umask (mode);
}
