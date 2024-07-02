#include "syscall.h"
#include <sys/uio.h>
#include <unistd.h>
#include <vfs_internal.h>

ssize_t readv (int fd, const struct iovec *iov, int count)
{
    int  i;
    long total = 0;
    for (i = 0; i < count; i++)
    {
        total += vfs_read (fd, iov->iov_base, iov->iov_len);
        iov++;
    }
    return total;
}
