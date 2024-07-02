#include "syscall.h"
#include <errno.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <vfs_internal.h>

int isatty (int fd)
{
    struct winsize wsz;
    unsigned long  r = vfs_ioctl (fd, TIOCGWINSZ, &wsz);
    if (r == 0)
        return 1;
    if (errno != EBADF)
        errno = ENOTTY;
    return 0;
}
