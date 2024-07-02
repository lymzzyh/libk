struct semid_ds {
    struct ipc_perm sem_perm;
    unsigned long   __sem_otime_lo;
    unsigned long   __sem_otime_hi;
    unsigned long   __sem_ctime_lo;
    unsigned long   __sem_ctime_hi;
    unsigned short  sem_nsems;
    char            __sem_nsems_pad[sizeof (long) - sizeof (short)];
    long            __reserved3;
    long            __reserved4;
    time_t          sem_otime;
    time_t          sem_ctime;
};
