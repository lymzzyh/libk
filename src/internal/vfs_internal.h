#ifndef __VFS_INTERNAL_H__
#define __VFS_INTERNAL_H__

#define __NEED_struct_timespec
#include <sys/types.h>

struct stat;
struct statfs;
extern int     vfs_fcntl (int fd, int cmd, ...);
extern int     vfs_ioctl (int fd, int req, ...);
extern int     vfs_open (const char *path, int oflags, ...);
extern int     vfs_close (int fd);
extern ssize_t vfs_read (int fd, void *buf, size_t nbytes);
extern ssize_t vfs_write (int fd, const void *buf, size_t nbytes);
extern int     vfs_unlink (const char *pathname);
extern int     vfs_rmdir (const char *pathname);
extern int     vfs_rename (const char *oldpath, const char *newpath);
extern int     vfs_stat (const char *path, struct stat *buf, int resolve);
extern int     vfs_access (const char *path, int amode);
extern int     vfs_dup (int fd);
extern int     vfs_dup2 (int fd1, int fd2);
extern int     vfs_fsync (int fd);
extern int     vfs_ftruncate (int fd, off_t length);
extern int     vfs_symlink (const char *path1, const char *path2);
extern off_t   vfs_lseek (int fd, off_t offset, int whence);
extern ssize_t vfs_readlink (const char *path, char *buf, size_t bufsize);
extern int     vfs_ftruncate (int fd, off_t length);
extern int     vfs_fstat (int fd, struct stat *buf);
extern int     vfs_fchmod (int fd, mode_t mode);
extern int     vfs_lchmod (const char *path, mode_t mode);
extern int     vfs_chown (const char *path, uid_t owner, gid_t group);
extern int     vfs_lchown (const char *path, uid_t owner, gid_t group);
extern int     vfs_utimens (const char *path, const struct timespec times[2]);
extern int     vfs_futimens (int fd, const struct timespec times[2]);
extern int     vfs_lutimens (const char *path, const struct timespec times[2]);
extern int     vfs_mkdir (const char *pathname, mode_t mode);
extern int     vfs_statfs (const char *path, struct statfs *buf);
extern int     vfs_fstatfs (int fd, struct statfs *buf);
extern int     vfs_stat (const char *path, struct stat *buf, int resolve);
extern mode_t  vfs_umask (mode_t mask);
extern int     vfs_link (const char *path1, const char *path2);

#endif /* __VFS_INTERNAL_H__ */