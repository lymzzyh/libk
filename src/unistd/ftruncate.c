#include "syscall.h"
#include <unistd.h>
#include <vfs_internal.h>

int ftruncate (int fd, off_t length)
{
    return vfs_ftruncate (fd, length);
}
#undef ftruncate64
weak_alias (ftruncate, ftruncate64);
