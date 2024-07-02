#define _GNU_SOURCE
#include "syscall.h"
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <vfs_internal.h>

int fcntl (int fd, int cmd, ...)
{
    unsigned long arg;
    va_list       ap;
    va_start (ap, cmd);
    arg = va_arg (ap, unsigned long);
    va_end (ap);
    if (cmd == F_SETFL)
        arg |= O_LARGEFILE;
    if (cmd == F_SETLKW)
        return vfs_fcntl (fd, cmd, (void *)arg);
    if (cmd == F_GETOWN)
    {
        struct f_owner_ex ex;
        int               ret = vfs_fcntl (fd, F_GETOWN_EX, &ex);
        if (ret == -EINVAL)
            return vfs_fcntl (fd, cmd, (void *)arg);
        if (ret)
            return (ret);
        return ex.type == F_OWNER_PGRP ? -ex.pid : ex.pid;
    }
    if (cmd == F_DUPFD_CLOEXEC)
    {
        int ret = vfs_fcntl (fd, F_DUPFD_CLOEXEC, arg);
        if (ret != -EINVAL)
        {
            if (ret >= 0)
                vfs_fcntl (ret, F_SETFD, FD_CLOEXEC);
            return (ret);
        }
        ret = vfs_fcntl (fd, F_DUPFD_CLOEXEC, 0);
        if (ret != -EINVAL)
        {
            if (ret >= 0)
                vfs_close (ret);
            return (-EINVAL);
        }
        ret = vfs_fcntl (fd, F_DUPFD, arg);
        if (ret >= 0)
            vfs_fcntl (ret, F_SETFD, FD_CLOEXEC);
        return (ret);
    }
    switch (cmd)
    {
    case F_SETLK:
    case F_GETLK:
    case F_GETOWN_EX:
    case F_SETOWN_EX:
        return vfs_fcntl (fd, cmd, (void *)arg);
    default:
        return vfs_fcntl (fd, cmd, arg);
    }
}
