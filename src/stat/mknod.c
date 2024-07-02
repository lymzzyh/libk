#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int mknod (const char *path, mode_t mode, dev_t dev)
{
    int ret = -1;

    switch (mode & S_IFMT)
    {
    case S_IFIFO:
        ret = mkfifo (path, mode & ~S_IFMT);
        break;

    case S_IFDIR:
        ret = mkdir (path, mode & ~S_IFMT);
        break;

    case S_IFREG:
        ret = creat (path, mode & ~S_IFMT);
        if (ret >= 0)
        {
            ret = close (ret);
        }
        break;

    default:
        break;
    }

    return ret;
}
