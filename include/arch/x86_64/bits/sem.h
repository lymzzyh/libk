struct semid_ds {
    struct ipc_perm sem_perm;
    time_t          sem_otime;
    long            __reserved1;
    time_t          sem_ctime;
    long            __reserved2;
    unsigned short  sem_nsems;
    char            __sem_nsems_pad[sizeof (long) - sizeof (short)];
    long            __reserved3;
    long            __reserved4;
};
