#include "stdio_impl.h"

int __lockfile (FILE *f)
{
    return 0;
}

void __unlockfile (FILE *f) {}

void __lock (volatile int *l) {}

void __unlock (volatile int *l) {}
