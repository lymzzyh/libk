#include "stdio_impl.h"
#include "syscall.h"
#include <dirent.h>
#include <errno.h>
#include <stddef.h>
#include <vfs_internal.h>

#include "__dirent.h"

int vfs_getdents (unsigned int fd, struct dirent *dirent, unsigned int count)
{
    int len = 0;
    int i;
    if (fd < 3)
    {
        return -EBADFD;
    }
    /* struct dirent **/
    len = vfs_read (fd, (void *)dirent, count);
    for (i = 0; i < count / sizeof (struct dirent); i++)
    {
        dirent[i].d_reclen = sizeof (struct dirent);
    }

    // todo set entry->d_off
    return len;
}

typedef char dirstream_buf_alignment_check
    [1 - 2 * (int)(offsetof (struct __dirstream, buf) % sizeof (off_t))];

struct dirent *readdir (DIR *dir)
{
    struct dirent *de;

    if (dir->buf_pos >= dir->buf_end)
    {
        int len = vfs_getdents (dir->fd, (struct dirent *)dir->buf,
                                sizeof dir->buf);
        if (len <= 0)
        {
            if (len < 0 && len != -ENOENT)
                errno = -len;
            return 0;
        }
        dir->buf_end = len;
        dir->buf_pos = 0;
    }
    de = (void *)(dir->buf + dir->buf_pos);
    dir->buf_pos += de->d_reclen;
    dir->tell = de->d_off;
    return de;
}

weak_alias (readdir, readdir64);
