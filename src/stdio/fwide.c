#include "locale_impl.h"
#include "stdio_impl.h"
#include <wchar.h>

int fwide (FILE *f, int mode)
{
    FLOCK (f);
    if (mode)
    {
        if (!f->mode)
            f->mode = mode > 0 ? 1 : -1;
    }
    mode = f->mode;
    FUNLOCK (f);
    return mode;
}
