#ifndef __FIFO_INTERNAL_H__
#define __FIFO_INTERNAL_H__

#include <sys/types.h>

int ttos_fifo_size_get (void);
int ttos_mkfifo (const char *pathname, mode_t mode, size_t bufsize);

#endif /* __FIFO_INTERNAL_H__ */