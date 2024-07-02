#include <errno.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int clock_getcpuclockid (pid_t pid, clockid_t *clk)
{
    printf ("%s unimplement!!!", __func__);
    return -1;
}
