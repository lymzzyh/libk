#ifndef __TIME_INTERNAL_H__
#define __TIME_INTERNAL_H__

#include <sys/types.h>
#define __NEED_struct_timespec
#include <bits/alltypes.h>
#include <time.h>

int kernel_clock_getres (clockid_t clockid, struct timespec64 *res);
int kernel_clock_gettime64 (clockid_t clk, struct timespec64 *ts);
int kernel_clock_nanosleep (clockid_t clockid, int flags,
                            const struct timespec64 *rqtp, struct timespec64 *rmtp);
int kernel_clock_settime (clockid_t clock_id, const struct timespec64 *tp);
int kernel_nanosleep (const struct timespec64 *_rqtp, struct timespec64 *_rmtp);
unsigned long long ttosGetSystemTicks (void);

#endif /* __TIME_INTERNAL_H__ */
