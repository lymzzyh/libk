#define _BSD_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <vfs_internal.h>
int fstat (int fd, struct stat *st)
{
    if (fd < 0)
        return (-EBADF);
    return vfs_fstat (fd, st);
}

#if !_REDIR_TIME64
weak_alias (fstat, fstat64);
#endif
