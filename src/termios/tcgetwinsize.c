#define _GNU_SOURCE
#include "syscall.h"
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <vfs_internal.h>

int tcgetwinsize (int fd, struct winsize *wsz)
{
    return vfs_ioctl (fd, TIOCGWINSZ, wsz);
}
