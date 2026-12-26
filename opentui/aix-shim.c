/*
 * libc entry points that the generated OpenTUI C must not call by their plain names.
 * AIX headers map some functions to other symbols (fstat -> fstat64x, recvmsg -> nrecvmsg, ...),
 * so they are called here through the real headers. aix-rename.h renames the callers.
 */
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/thread.h>
#include <errno.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <termios.h>
#include <time.h>

/* The Zig definitions in std/c/aix.zig assume these. */
_Static_assert(sizeof(struct stat) == 176, "struct stat");
_Static_assert(offsetof(struct stat, st_size) == 168, "st_size");
_Static_assert(sizeof(struct timespec) == 16, "struct timespec");
_Static_assert(sizeof(pthread_mutex_t) == 64, "pthread_mutex_t");
_Static_assert(sizeof(pthread_t) == 4, "pthread_t");
_Static_assert(MSG_EOR == 0x8, "MSG_EOR");

int zaix_fstat(int fd, struct stat *st) { return fstat(fd, st); }
int zaix_fstatat(int fd, const char *path, struct stat *st, int flags) { return fstatat(fd, path, st, flags); }
int zaix_clock_gettime(long id, struct timespec *ts) { return clock_gettime((clockid_t)id, ts); }
int zaix_clock_getres(long id, struct timespec *ts) { return clock_getres((clockid_t)id, ts); }
int zaix_sigaction(int sig, const struct sigaction *act, struct sigaction *old) { return sigaction(sig, act, old); }
ssize_t zaix_recvmsg(int fd, struct msghdr *msg, int flags) { return recvmsg(fd, msg, flags); }
int zaix_bind(int fd, const struct sockaddr *addr, socklen_t len) { return bind(fd, addr, len); }
int zaix_connect(int fd, const struct sockaddr *addr, socklen_t len) { return connect(fd, addr, len); }

/* AIX's flock lives in libbsd; OpenTUI does not lock files. */
int zaix_flock(int fd, int op) {
    (void)fd;
    (void)op;
    errno = ENOTSUP;
    return -1;
}

int zaix_thread_wait(int ms) { return thread_wait(ms); }
int zaix_thread_post(long tid) { return thread_post((tid_t)tid); }
long zaix_thread_self(void) { return (long)thread_self(); }
