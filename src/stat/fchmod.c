#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <vfs_internal.h>

int fchmod (int fd, mode_t mode)
{
    return vfs_fchmod (fd, mode);
}
