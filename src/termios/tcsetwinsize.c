#define _GNU_SOURCE
#include "syscall.h"
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <vfs_internal.h>

int tcsetwinsize (int fd, const struct winsize *wsz)
{
    return vfs_ioctl (fd, TIOCSWINSZ, wsz);
}
