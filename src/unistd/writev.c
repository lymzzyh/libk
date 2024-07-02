#include "syscall.h"
#include <fcntl.h>
#include <sys/uio.h>
#include <vfs_internal.h>

ssize_t writev (int fd, const struct iovec *iov, int count)
{
    int  i;
    long total = 0;
    for (i = 0; i < count; i++)
    {
        if (iov->iov_base && iov->iov_len)
        {
            total += vfs_write (fd, iov->iov_base, iov->iov_len);
        }
        iov++;
    }
    return total;
}
