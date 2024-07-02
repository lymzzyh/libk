#include <vfs_internal.h>

int futimens (int fd, const struct timespec times[2])
{
    return vfs_futimens (fd, times);
}
