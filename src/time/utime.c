#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <utime.h>
#include <vfs_internal.h>

int utime (const char *path, const struct utimbuf *times)
{
    return vfs_utimens (
        path, times ? ((struct timespec[2]){ { .tv_sec = times->actime },
                                             { .tv_sec = times->modtime } })
                    : 0);
}
