#include <fcntl.h>
#include <sys/stat.h>
#include <vfs_internal.h>

int lstat (const char *restrict path, struct stat *restrict buf)
{
    return vfs_stat (path, buf, 0);
}

#if !_REDIR_TIME64
weak_alias (lstat, lstat64);
#endif
