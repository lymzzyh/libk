#include "stdio_impl.h"
#include <sys/ioctl.h>
#include <vfs_internal.h>

size_t __stdout_write (FILE *f, const unsigned char *buf, size_t len)
{
    struct winsize wsz;
    f->write = __stdio_write;
    if (!(f->flags & F_SVB) && vfs_ioctl (f->fd, TIOCGWINSZ, &wsz))
        f->lbf = -1;
    return __stdio_write (f, buf, len);
}
