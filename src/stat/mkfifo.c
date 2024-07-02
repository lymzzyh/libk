#include <fifo_internal.h>
#include <sys/stat.h>

int mkfifo (const char *path, mode_t mode)
{
    int size;

    size = ttos_fifo_size_get ();

    return ttos_mkfifo (path, mode, size);
}
