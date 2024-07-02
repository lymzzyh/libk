#ifndef __TIME_INTERNAL_H__
#define __TIME_INTERNAL_H__

#include <sys/types.h>
#define __NEED_struct_timespec
#include <bits/alltypes.h>

int kernel_clock_getres (clockid_t clockid, struct timespec *res);
int kernel_clock_gettime64 (clockid_t clk, struct timespec *ts);
int kernel_clock_nanosleep (clockid_t clockid, int flags,
                            const struct timespec *rqtp, struct timespec *rmtp);
int kernel_clock_settime (clockid_t clock_id, const struct timespec *tp);
int kernel_nanosleep (const struct timespec *_rqtp, struct timespec *_rmtp);
unsigned long long ttosGetSystemTicks (void);

#endif /* __TIME_INTERNAL_H__ */
