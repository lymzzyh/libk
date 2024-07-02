#include <fcntl.h>
#include <sys/stat.h>
#include <vfs_internal.h>

int stat (const char *restrict path, struct stat *restrict buf)
{
    return vfs_stat (path, buf, 1);
}

#if !_REDIR_TIME64
weak_alias (stat, stat64);
#endif
