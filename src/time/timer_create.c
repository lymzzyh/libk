#if 0
#include <limits.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <time.h>

struct ksigevent {
	union sigval sigev_value;
	int sigev_signo;
	int sigev_notify;
	int sigev_tid;
};

int timer_create(clockid_t clk, struct sigevent *restrict evp, timer_t *restrict res)
{
    printf("%s unimplement!!!\n", __func__);
	return -1;
}
#endif