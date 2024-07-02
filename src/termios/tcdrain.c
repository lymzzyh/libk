#define _GNU_SOURCE
#include "syscall.h"
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <vfs_internal.h>

int tcdrain (int fd)
{
    return vfs_ioctl (fd, TCSBRK, 1);
}
