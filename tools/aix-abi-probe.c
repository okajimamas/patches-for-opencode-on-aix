/* Prints AIX constants and structure sizes. Build and run on AIX, in 64-bit mode:
 * clang -m64 aix-abi-probe.c -o probe && ./probe > aix-abi.txt */
#define _ALL_SOURCE 1
#define _LARGE_FILES 1
#include <stdio.h>
#include <stddef.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <poll.h>
#include <pthread.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <dirent.h>
#include <dlfcn.h>
#include <semaphore.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#define C(x) printf(#x " %lld\n",(long long)(x));
#define T(t) printf("sizeof " #t " %d align %d signed %d\n",(int)sizeof(t),(int)_Alignof(t),((t)-1)<(t)1);
#define S(t) printf("sizeof " #t " %d align %d\n",(int)sizeof(t),(int)_Alignof(t));
#define O(t,f) printf(#t "." #f " off %d size %d\n",(int)offsetof(t,f),(int)sizeof(((t*)0)->f));
int main(void){
#ifdef EPERM
C(EPERM)
#else
puts("EPERM undefined");
#endif
#ifdef ENOENT
C(ENOENT)
#else
puts("ENOENT undefined");
#endif
#ifdef ESRCH
C(ESRCH)
#else
puts("ESRCH undefined");
#endif
#ifdef EINTR
C(EINTR)
#else
puts("EINTR undefined");
#endif
#ifdef EIO
C(EIO)
#else
puts("EIO undefined");
#endif
#ifdef ENXIO
C(ENXIO)
#else
puts("ENXIO undefined");
#endif
#ifdef E2BIG
C(E2BIG)
#else
puts("E2BIG undefined");
#endif
#ifdef ENOEXEC
C(ENOEXEC)
#else
puts("ENOEXEC undefined");
#endif
#ifdef EBADF
C(EBADF)
#else
puts("EBADF undefined");
#endif
#ifdef ECHILD
C(ECHILD)
#else
puts("ECHILD undefined");
#endif
#ifdef EAGAIN
C(EAGAIN)
#else
puts("EAGAIN undefined");
#endif
#ifdef ENOMEM
C(ENOMEM)
#else
puts("ENOMEM undefined");
#endif
#ifdef EACCES
C(EACCES)
#else
puts("EACCES undefined");
#endif
#ifdef EFAULT
C(EFAULT)
#else
puts("EFAULT undefined");
#endif
#ifdef ENOTBLK
C(ENOTBLK)
#else
puts("ENOTBLK undefined");
#endif
#ifdef EBUSY
C(EBUSY)
#else
puts("EBUSY undefined");
#endif
#ifdef EEXIST
C(EEXIST)
#else
puts("EEXIST undefined");
#endif
#ifdef EXDEV
C(EXDEV)
#else
puts("EXDEV undefined");
#endif
#ifdef ENODEV
C(ENODEV)
#else
puts("ENODEV undefined");
#endif
#ifdef ENOTDIR
C(ENOTDIR)
#else
puts("ENOTDIR undefined");
#endif
#ifdef EISDIR
C(EISDIR)
#else
puts("EISDIR undefined");
#endif
#ifdef EINVAL
C(EINVAL)
#else
puts("EINVAL undefined");
#endif
#ifdef ENFILE
C(ENFILE)
#else
puts("ENFILE undefined");
#endif
#ifdef EMFILE
C(EMFILE)
#else
puts("EMFILE undefined");
#endif
#ifdef ENOTTY
C(ENOTTY)
#else
puts("ENOTTY undefined");
#endif
#ifdef ETXTBSY
C(ETXTBSY)
#else
puts("ETXTBSY undefined");
#endif
#ifdef EFBIG
C(EFBIG)
#else
puts("EFBIG undefined");
#endif
#ifdef ENOSPC
C(ENOSPC)
#else
puts("ENOSPC undefined");
#endif
#ifdef ESPIPE
C(ESPIPE)
#else
puts("ESPIPE undefined");
#endif
#ifdef EROFS
C(EROFS)
#else
puts("EROFS undefined");
#endif
#ifdef EMLINK
C(EMLINK)
#else
puts("EMLINK undefined");
#endif
#ifdef EPIPE
C(EPIPE)
#else
puts("EPIPE undefined");
#endif
#ifdef EDOM
C(EDOM)
#else
puts("EDOM undefined");
#endif
#ifdef ERANGE
C(ERANGE)
#else
puts("ERANGE undefined");
#endif
#ifdef ENOMSG
C(ENOMSG)
#else
puts("ENOMSG undefined");
#endif
#ifdef EIDRM
C(EIDRM)
#else
puts("EIDRM undefined");
#endif
#ifdef EDEADLK
C(EDEADLK)
#else
puts("EDEADLK undefined");
#endif
#ifdef ENOLCK
C(ENOLCK)
#else
puts("ENOLCK undefined");
#endif
#ifdef ENOTREADY
C(ENOTREADY)
#else
puts("ENOTREADY undefined");
#endif
#ifdef EWOULDBLOCK
C(EWOULDBLOCK)
#else
puts("EWOULDBLOCK undefined");
#endif
#ifdef EINPROGRESS
C(EINPROGRESS)
#else
puts("EINPROGRESS undefined");
#endif
#ifdef EALREADY
C(EALREADY)
#else
puts("EALREADY undefined");
#endif
#ifdef ENOTSOCK
C(ENOTSOCK)
#else
puts("ENOTSOCK undefined");
#endif
#ifdef EDESTADDRREQ
C(EDESTADDRREQ)
#else
puts("EDESTADDRREQ undefined");
#endif
#ifdef EMSGSIZE
C(EMSGSIZE)
#else
puts("EMSGSIZE undefined");
#endif
#ifdef EPROTOTYPE
C(EPROTOTYPE)
#else
puts("EPROTOTYPE undefined");
#endif
#ifdef ENOPROTOOPT
C(ENOPROTOOPT)
#else
puts("ENOPROTOOPT undefined");
#endif
#ifdef EPROTONOSUPPORT
C(EPROTONOSUPPORT)
#else
puts("EPROTONOSUPPORT undefined");
#endif
#ifdef ESOCKTNOSUPPORT
C(ESOCKTNOSUPPORT)
#else
puts("ESOCKTNOSUPPORT undefined");
#endif
#ifdef EOPNOTSUPP
C(EOPNOTSUPP)
#else
puts("EOPNOTSUPP undefined");
#endif
#ifdef EPFNOSUPPORT
C(EPFNOSUPPORT)
#else
puts("EPFNOSUPPORT undefined");
#endif
#ifdef EAFNOSUPPORT
C(EAFNOSUPPORT)
#else
puts("EAFNOSUPPORT undefined");
#endif
#ifdef EADDRINUSE
C(EADDRINUSE)
#else
puts("EADDRINUSE undefined");
#endif
#ifdef EADDRNOTAVAIL
C(EADDRNOTAVAIL)
#else
puts("EADDRNOTAVAIL undefined");
#endif
#ifdef ENETDOWN
C(ENETDOWN)
#else
puts("ENETDOWN undefined");
#endif
#ifdef ENETUNREACH
C(ENETUNREACH)
#else
puts("ENETUNREACH undefined");
#endif
#ifdef ENETRESET
C(ENETRESET)
#else
puts("ENETRESET undefined");
#endif
#ifdef ECONNABORTED
C(ECONNABORTED)
#else
puts("ECONNABORTED undefined");
#endif
#ifdef ECONNRESET
C(ECONNRESET)
#else
puts("ECONNRESET undefined");
#endif
#ifdef ENOBUFS
C(ENOBUFS)
#else
puts("ENOBUFS undefined");
#endif
#ifdef EISCONN
C(EISCONN)
#else
puts("EISCONN undefined");
#endif
#ifdef ENOTCONN
C(ENOTCONN)
#else
puts("ENOTCONN undefined");
#endif
#ifdef ESHUTDOWN
C(ESHUTDOWN)
#else
puts("ESHUTDOWN undefined");
#endif
#ifdef ETIMEDOUT
C(ETIMEDOUT)
#else
puts("ETIMEDOUT undefined");
#endif
#ifdef ECONNREFUSED
C(ECONNREFUSED)
#else
puts("ECONNREFUSED undefined");
#endif
#ifdef EHOSTDOWN
C(EHOSTDOWN)
#else
puts("EHOSTDOWN undefined");
#endif
#ifdef EHOSTUNREACH
C(EHOSTUNREACH)
#else
puts("EHOSTUNREACH undefined");
#endif
#ifdef ELOOP
C(ELOOP)
#else
puts("ELOOP undefined");
#endif
#ifdef ENAMETOOLONG
C(ENAMETOOLONG)
#else
puts("ENAMETOOLONG undefined");
#endif
#ifdef ENOTEMPTY
C(ENOTEMPTY)
#else
puts("ENOTEMPTY undefined");
#endif
#ifdef EDQUOT
C(EDQUOT)
#else
puts("EDQUOT undefined");
#endif
#ifdef ESTALE
C(ESTALE)
#else
puts("ESTALE undefined");
#endif
#ifdef ENOSYS
C(ENOSYS)
#else
puts("ENOSYS undefined");
#endif
#ifdef ECANCELED
C(ECANCELED)
#else
puts("ECANCELED undefined");
#endif
#ifdef EOVERFLOW
C(EOVERFLOW)
#else
puts("EOVERFLOW undefined");
#endif
#ifdef EILSEQ
C(EILSEQ)
#else
puts("EILSEQ undefined");
#endif
#ifdef EPROTO
C(EPROTO)
#else
puts("EPROTO undefined");
#endif
#ifdef ENOTSUP
C(ENOTSUP)
#else
puts("ENOTSUP undefined");
#endif
#ifdef EBADMSG
C(EBADMSG)
#else
puts("EBADMSG undefined");
#endif
#ifdef ENOLINK
C(ENOLINK)
#else
puts("ENOLINK undefined");
#endif
#ifdef EOWNERDEAD
C(EOWNERDEAD)
#else
puts("EOWNERDEAD undefined");
#endif
#ifdef ENOTRECOVERABLE
C(ENOTRECOVERABLE)
#else
puts("ENOTRECOVERABLE undefined");
#endif
#ifdef ETIME
C(ETIME)
#else
puts("ETIME undefined");
#endif
#ifdef ENODATA
C(ENODATA)
#else
puts("ENODATA undefined");
#endif
#ifdef EMULTIHOP
C(EMULTIHOP)
#else
puts("EMULTIHOP undefined");
#endif
#ifdef O_RDONLY
C(O_RDONLY)
#else
puts("O_RDONLY undefined");
#endif
#ifdef O_WRONLY
C(O_WRONLY)
#else
puts("O_WRONLY undefined");
#endif
#ifdef O_RDWR
C(O_RDWR)
#else
puts("O_RDWR undefined");
#endif
#ifdef O_APPEND
C(O_APPEND)
#else
puts("O_APPEND undefined");
#endif
#ifdef O_CREAT
C(O_CREAT)
#else
puts("O_CREAT undefined");
#endif
#ifdef O_EXCL
C(O_EXCL)
#else
puts("O_EXCL undefined");
#endif
#ifdef O_TRUNC
C(O_TRUNC)
#else
puts("O_TRUNC undefined");
#endif
#ifdef O_NONBLOCK
C(O_NONBLOCK)
#else
puts("O_NONBLOCK undefined");
#endif
#ifdef O_NDELAY
C(O_NDELAY)
#else
puts("O_NDELAY undefined");
#endif
#ifdef O_NOCTTY
C(O_NOCTTY)
#else
puts("O_NOCTTY undefined");
#endif
#ifdef O_CLOEXEC
C(O_CLOEXEC)
#else
puts("O_CLOEXEC undefined");
#endif
#ifdef O_DIRECTORY
C(O_DIRECTORY)
#else
puts("O_DIRECTORY undefined");
#endif
#ifdef O_NOFOLLOW
C(O_NOFOLLOW)
#else
puts("O_NOFOLLOW undefined");
#endif
#ifdef O_SYNC
C(O_SYNC)
#else
puts("O_SYNC undefined");
#endif
#ifdef O_DSYNC
C(O_DSYNC)
#else
puts("O_DSYNC undefined");
#endif
#ifdef O_LARGEFILE
C(O_LARGEFILE)
#else
puts("O_LARGEFILE undefined");
#endif
#ifdef O_SEARCH
C(O_SEARCH)
#else
puts("O_SEARCH undefined");
#endif
#ifdef O_EXEC
C(O_EXEC)
#else
puts("O_EXEC undefined");
#endif
#ifdef O_DIRECT
C(O_DIRECT)
#else
puts("O_DIRECT undefined");
#endif
#ifdef F_DUPFD
C(F_DUPFD)
#else
puts("F_DUPFD undefined");
#endif
#ifdef F_GETFD
C(F_GETFD)
#else
puts("F_GETFD undefined");
#endif
#ifdef F_SETFD
C(F_SETFD)
#else
puts("F_SETFD undefined");
#endif
#ifdef F_GETFL
C(F_GETFL)
#else
puts("F_GETFL undefined");
#endif
#ifdef F_SETFL
C(F_SETFL)
#else
puts("F_SETFL undefined");
#endif
#ifdef F_GETLK
C(F_GETLK)
#else
puts("F_GETLK undefined");
#endif
#ifdef F_SETLK
C(F_SETLK)
#else
puts("F_SETLK undefined");
#endif
#ifdef F_SETLKW
C(F_SETLKW)
#else
puts("F_SETLKW undefined");
#endif
#ifdef F_DUPFD_CLOEXEC
C(F_DUPFD_CLOEXEC)
#else
puts("F_DUPFD_CLOEXEC undefined");
#endif
#ifdef FD_CLOEXEC
C(FD_CLOEXEC)
#else
puts("FD_CLOEXEC undefined");
#endif
#ifdef F_RDLCK
C(F_RDLCK)
#else
puts("F_RDLCK undefined");
#endif
#ifdef F_WRLCK
C(F_WRLCK)
#else
puts("F_WRLCK undefined");
#endif
#ifdef F_UNLCK
C(F_UNLCK)
#else
puts("F_UNLCK undefined");
#endif
#ifdef AT_FDCWD
C(AT_FDCWD)
#else
puts("AT_FDCWD undefined");
#endif
#ifdef AT_SYMLINK_NOFOLLOW
C(AT_SYMLINK_NOFOLLOW)
#else
puts("AT_SYMLINK_NOFOLLOW undefined");
#endif
#ifdef AT_REMOVEDIR
C(AT_REMOVEDIR)
#else
puts("AT_REMOVEDIR undefined");
#endif
#ifdef AT_EACCESS
C(AT_EACCESS)
#else
puts("AT_EACCESS undefined");
#endif
#ifdef AT_SYMLINK_FOLLOW
C(AT_SYMLINK_FOLLOW)
#else
puts("AT_SYMLINK_FOLLOW undefined");
#endif
#ifdef R_OK
C(R_OK)
#else
puts("R_OK undefined");
#endif
#ifdef W_OK
C(W_OK)
#else
puts("W_OK undefined");
#endif
#ifdef X_OK
C(X_OK)
#else
puts("X_OK undefined");
#endif
#ifdef F_OK
C(F_OK)
#else
puts("F_OK undefined");
#endif
#ifdef UTIME_NOW
C(UTIME_NOW)
#else
puts("UTIME_NOW undefined");
#endif
#ifdef UTIME_OMIT
C(UTIME_OMIT)
#else
puts("UTIME_OMIT undefined");
#endif
#ifdef SIGHUP
C(SIGHUP)
#else
puts("SIGHUP undefined");
#endif
#ifdef SIGINT
C(SIGINT)
#else
puts("SIGINT undefined");
#endif
#ifdef SIGQUIT
C(SIGQUIT)
#else
puts("SIGQUIT undefined");
#endif
#ifdef SIGILL
C(SIGILL)
#else
puts("SIGILL undefined");
#endif
#ifdef SIGTRAP
C(SIGTRAP)
#else
puts("SIGTRAP undefined");
#endif
#ifdef SIGABRT
C(SIGABRT)
#else
puts("SIGABRT undefined");
#endif
#ifdef SIGEMT
C(SIGEMT)
#else
puts("SIGEMT undefined");
#endif
#ifdef SIGFPE
C(SIGFPE)
#else
puts("SIGFPE undefined");
#endif
#ifdef SIGKILL
C(SIGKILL)
#else
puts("SIGKILL undefined");
#endif
#ifdef SIGBUS
C(SIGBUS)
#else
puts("SIGBUS undefined");
#endif
#ifdef SIGSEGV
C(SIGSEGV)
#else
puts("SIGSEGV undefined");
#endif
#ifdef SIGSYS
C(SIGSYS)
#else
puts("SIGSYS undefined");
#endif
#ifdef SIGPIPE
C(SIGPIPE)
#else
puts("SIGPIPE undefined");
#endif
#ifdef SIGALRM
C(SIGALRM)
#else
puts("SIGALRM undefined");
#endif
#ifdef SIGTERM
C(SIGTERM)
#else
puts("SIGTERM undefined");
#endif
#ifdef SIGURG
C(SIGURG)
#else
puts("SIGURG undefined");
#endif
#ifdef SIGSTOP
C(SIGSTOP)
#else
puts("SIGSTOP undefined");
#endif
#ifdef SIGTSTP
C(SIGTSTP)
#else
puts("SIGTSTP undefined");
#endif
#ifdef SIGCONT
C(SIGCONT)
#else
puts("SIGCONT undefined");
#endif
#ifdef SIGCHLD
C(SIGCHLD)
#else
puts("SIGCHLD undefined");
#endif
#ifdef SIGTTIN
C(SIGTTIN)
#else
puts("SIGTTIN undefined");
#endif
#ifdef SIGTTOU
C(SIGTTOU)
#else
puts("SIGTTOU undefined");
#endif
#ifdef SIGIO
C(SIGIO)
#else
puts("SIGIO undefined");
#endif
#ifdef SIGXCPU
C(SIGXCPU)
#else
puts("SIGXCPU undefined");
#endif
#ifdef SIGXFSZ
C(SIGXFSZ)
#else
puts("SIGXFSZ undefined");
#endif
#ifdef SIGWINCH
C(SIGWINCH)
#else
puts("SIGWINCH undefined");
#endif
#ifdef SIGPWR
C(SIGPWR)
#else
puts("SIGPWR undefined");
#endif
#ifdef SIGUSR1
C(SIGUSR1)
#else
puts("SIGUSR1 undefined");
#endif
#ifdef SIGUSR2
C(SIGUSR2)
#else
puts("SIGUSR2 undefined");
#endif
#ifdef SIGPROF
C(SIGPROF)
#else
puts("SIGPROF undefined");
#endif
#ifdef SIGVTALRM
C(SIGVTALRM)
#else
puts("SIGVTALRM undefined");
#endif
#ifdef SIGDANGER
C(SIGDANGER)
#else
puts("SIGDANGER undefined");
#endif
#ifdef SIG_BLOCK
C(SIG_BLOCK)
#else
puts("SIG_BLOCK undefined");
#endif
#ifdef SIG_UNBLOCK
C(SIG_UNBLOCK)
#else
puts("SIG_UNBLOCK undefined");
#endif
#ifdef SIG_SETMASK
C(SIG_SETMASK)
#else
puts("SIG_SETMASK undefined");
#endif
#ifdef SA_ONSTACK
C(SA_ONSTACK)
#else
puts("SA_ONSTACK undefined");
#endif
#ifdef SA_RESETHAND
C(SA_RESETHAND)
#else
puts("SA_RESETHAND undefined");
#endif
#ifdef SA_RESTART
C(SA_RESTART)
#else
puts("SA_RESTART undefined");
#endif
#ifdef SA_SIGINFO
C(SA_SIGINFO)
#else
puts("SA_SIGINFO undefined");
#endif
#ifdef SA_NODEFER
C(SA_NODEFER)
#else
puts("SA_NODEFER undefined");
#endif
#ifdef SA_NOCLDWAIT
C(SA_NOCLDWAIT)
#else
puts("SA_NOCLDWAIT undefined");
#endif
#ifdef SA_NOCLDSTOP
C(SA_NOCLDSTOP)
#else
puts("SA_NOCLDSTOP undefined");
#endif
#ifdef NSIG
C(NSIG)
#else
puts("NSIG undefined");
#endif
#ifdef SIGSTKSZ
C(SIGSTKSZ)
#else
puts("SIGSTKSZ undefined");
#endif
#ifdef MINSIGSTKSZ
C(MINSIGSTKSZ)
#else
puts("MINSIGSTKSZ undefined");
#endif
#ifdef POLLIN
C(POLLIN)
#else
puts("POLLIN undefined");
#endif
#ifdef POLLPRI
C(POLLPRI)
#else
puts("POLLPRI undefined");
#endif
#ifdef POLLOUT
C(POLLOUT)
#else
puts("POLLOUT undefined");
#endif
#ifdef POLLRDNORM
C(POLLRDNORM)
#else
puts("POLLRDNORM undefined");
#endif
#ifdef POLLWRNORM
C(POLLWRNORM)
#else
puts("POLLWRNORM undefined");
#endif
#ifdef POLLRDBAND
C(POLLRDBAND)
#else
puts("POLLRDBAND undefined");
#endif
#ifdef POLLWRBAND
C(POLLWRBAND)
#else
puts("POLLWRBAND undefined");
#endif
#ifdef POLLERR
C(POLLERR)
#else
puts("POLLERR undefined");
#endif
#ifdef POLLHUP
C(POLLHUP)
#else
puts("POLLHUP undefined");
#endif
#ifdef POLLNVAL
C(POLLNVAL)
#else
puts("POLLNVAL undefined");
#endif
#ifdef AF_UNSPEC
C(AF_UNSPEC)
#else
puts("AF_UNSPEC undefined");
#endif
#ifdef AF_UNIX
C(AF_UNIX)
#else
puts("AF_UNIX undefined");
#endif
#ifdef AF_INET
C(AF_INET)
#else
puts("AF_INET undefined");
#endif
#ifdef AF_INET6
C(AF_INET6)
#else
puts("AF_INET6 undefined");
#endif
#ifdef SOCK_STREAM
C(SOCK_STREAM)
#else
puts("SOCK_STREAM undefined");
#endif
#ifdef SOCK_DGRAM
C(SOCK_DGRAM)
#else
puts("SOCK_DGRAM undefined");
#endif
#ifdef SOCK_RAW
C(SOCK_RAW)
#else
puts("SOCK_RAW undefined");
#endif
#ifdef SOCK_SEQPACKET
C(SOCK_SEQPACKET)
#else
puts("SOCK_SEQPACKET undefined");
#endif
#ifdef SOCK_CLOEXEC
C(SOCK_CLOEXEC)
#else
puts("SOCK_CLOEXEC undefined");
#endif
#ifdef SOCK_NONBLOCK
C(SOCK_NONBLOCK)
#else
puts("SOCK_NONBLOCK undefined");
#endif
#ifdef SOL_SOCKET
C(SOL_SOCKET)
#else
puts("SOL_SOCKET undefined");
#endif
#ifdef SO_ERROR
C(SO_ERROR)
#else
puts("SO_ERROR undefined");
#endif
#ifdef SO_REUSEADDR
C(SO_REUSEADDR)
#else
puts("SO_REUSEADDR undefined");
#endif
#ifdef SO_KEEPALIVE
C(SO_KEEPALIVE)
#else
puts("SO_KEEPALIVE undefined");
#endif
#ifdef SO_BROADCAST
C(SO_BROADCAST)
#else
puts("SO_BROADCAST undefined");
#endif
#ifdef SO_SNDBUF
C(SO_SNDBUF)
#else
puts("SO_SNDBUF undefined");
#endif
#ifdef SO_RCVBUF
C(SO_RCVBUF)
#else
puts("SO_RCVBUF undefined");
#endif
#ifdef SO_PEERID
C(SO_PEERID)
#else
puts("SO_PEERID undefined");
#endif
#ifdef SO_REUSEPORT
C(SO_REUSEPORT)
#else
puts("SO_REUSEPORT undefined");
#endif
#ifdef SO_SNDTIMEO
C(SO_SNDTIMEO)
#else
puts("SO_SNDTIMEO undefined");
#endif
#ifdef SO_RCVTIMEO
C(SO_RCVTIMEO)
#else
puts("SO_RCVTIMEO undefined");
#endif
#ifdef SO_LINGER
C(SO_LINGER)
#else
puts("SO_LINGER undefined");
#endif
#ifdef SO_TYPE
C(SO_TYPE)
#else
puts("SO_TYPE undefined");
#endif
#ifdef SOMAXCONN
C(SOMAXCONN)
#else
puts("SOMAXCONN undefined");
#endif
#ifdef SHUT_RD
C(SHUT_RD)
#else
puts("SHUT_RD undefined");
#endif
#ifdef SHUT_WR
C(SHUT_WR)
#else
puts("SHUT_WR undefined");
#endif
#ifdef SHUT_RDWR
C(SHUT_RDWR)
#else
puts("SHUT_RDWR undefined");
#endif
#ifdef MSG_OOB
C(MSG_OOB)
#else
puts("MSG_OOB undefined");
#endif
#ifdef MSG_PEEK
C(MSG_PEEK)
#else
puts("MSG_PEEK undefined");
#endif
#ifdef MSG_DONTWAIT
C(MSG_DONTWAIT)
#else
puts("MSG_DONTWAIT undefined");
#endif
#ifdef MSG_WAITALL
C(MSG_WAITALL)
#else
puts("MSG_WAITALL undefined");
#endif
#ifdef MSG_TRUNC
C(MSG_TRUNC)
#else
puts("MSG_TRUNC undefined");
#endif
#ifdef MSG_CTRUNC
C(MSG_CTRUNC)
#else
puts("MSG_CTRUNC undefined");
#endif
#ifdef MSG_NOSIGNAL
C(MSG_NOSIGNAL)
#else
puts("MSG_NOSIGNAL undefined");
#endif
#ifdef SCM_RIGHTS
C(SCM_RIGHTS)
#else
puts("SCM_RIGHTS undefined");
#endif
#ifdef IPPROTO_TCP
C(IPPROTO_TCP)
#else
puts("IPPROTO_TCP undefined");
#endif
#ifdef IPPROTO_UDP
C(IPPROTO_UDP)
#else
puts("IPPROTO_UDP undefined");
#endif
#ifdef IPPROTO_IPV6
C(IPPROTO_IPV6)
#else
puts("IPPROTO_IPV6 undefined");
#endif
#ifdef IPV6_V6ONLY
C(IPV6_V6ONLY)
#else
puts("IPV6_V6ONLY undefined");
#endif
#ifdef TCP_NODELAY
C(TCP_NODELAY)
#else
puts("TCP_NODELAY undefined");
#endif
#ifdef CLOCK_REALTIME
C(CLOCK_REALTIME)
#else
puts("CLOCK_REALTIME undefined");
#endif
#ifdef CLOCK_MONOTONIC
C(CLOCK_MONOTONIC)
#else
puts("CLOCK_MONOTONIC undefined");
#endif
#ifdef CLOCK_PROCESS_CPUTIME_ID
C(CLOCK_PROCESS_CPUTIME_ID)
#else
puts("CLOCK_PROCESS_CPUTIME_ID undefined");
#endif
#ifdef CLOCK_THREAD_CPUTIME_ID
C(CLOCK_THREAD_CPUTIME_ID)
#else
puts("CLOCK_THREAD_CPUTIME_ID undefined");
#endif
#ifdef PROT_NONE
C(PROT_NONE)
#else
puts("PROT_NONE undefined");
#endif
#ifdef PROT_READ
C(PROT_READ)
#else
puts("PROT_READ undefined");
#endif
#ifdef PROT_WRITE
C(PROT_WRITE)
#else
puts("PROT_WRITE undefined");
#endif
#ifdef PROT_EXEC
C(PROT_EXEC)
#else
puts("PROT_EXEC undefined");
#endif
#ifdef MAP_SHARED
C(MAP_SHARED)
#else
puts("MAP_SHARED undefined");
#endif
#ifdef MAP_PRIVATE
C(MAP_PRIVATE)
#else
puts("MAP_PRIVATE undefined");
#endif
#ifdef MAP_FIXED
C(MAP_FIXED)
#else
puts("MAP_FIXED undefined");
#endif
#ifdef MAP_ANON
C(MAP_ANON)
#else
puts("MAP_ANON undefined");
#endif
#ifdef MAP_FAILED
C(MAP_FAILED)
#else
puts("MAP_FAILED undefined");
#endif
#ifdef MS_SYNC
C(MS_SYNC)
#else
puts("MS_SYNC undefined");
#endif
#ifdef MS_ASYNC
C(MS_ASYNC)
#else
puts("MS_ASYNC undefined");
#endif
#ifdef MS_INVALIDATE
C(MS_INVALIDATE)
#else
puts("MS_INVALIDATE undefined");
#endif
#ifdef MADV_DONTNEED
C(MADV_DONTNEED)
#else
puts("MADV_DONTNEED undefined");
#endif
#ifdef _SC_PAGESIZE
C(_SC_PAGESIZE)
#else
puts("_SC_PAGESIZE undefined");
#endif
#ifdef _SC_NPROCESSORS_ONLN
C(_SC_NPROCESSORS_ONLN)
#else
puts("_SC_NPROCESSORS_ONLN undefined");
#endif
#ifdef _SC_OPEN_MAX
C(_SC_OPEN_MAX)
#else
puts("_SC_OPEN_MAX undefined");
#endif
#ifdef _SC_IOV_MAX
C(_SC_IOV_MAX)
#else
puts("_SC_IOV_MAX undefined");
#endif
#ifdef SEEK_SET
C(SEEK_SET)
#else
puts("SEEK_SET undefined");
#endif
#ifdef SEEK_CUR
C(SEEK_CUR)
#else
puts("SEEK_CUR undefined");
#endif
#ifdef SEEK_END
C(SEEK_END)
#else
puts("SEEK_END undefined");
#endif
#ifdef RLIMIT_NOFILE
C(RLIMIT_NOFILE)
#else
puts("RLIMIT_NOFILE undefined");
#endif
#ifdef RLIMIT_CORE
C(RLIMIT_CORE)
#else
puts("RLIMIT_CORE undefined");
#endif
#ifdef RLIMIT_STACK
C(RLIMIT_STACK)
#else
puts("RLIMIT_STACK undefined");
#endif
#ifdef RLIMIT_DATA
C(RLIMIT_DATA)
#else
puts("RLIMIT_DATA undefined");
#endif
#ifdef RLIMIT_CPU
C(RLIMIT_CPU)
#else
puts("RLIMIT_CPU undefined");
#endif
#ifdef RLIMIT_FSIZE
C(RLIMIT_FSIZE)
#else
puts("RLIMIT_FSIZE undefined");
#endif
#ifdef RLIMIT_AS
C(RLIMIT_AS)
#else
puts("RLIMIT_AS undefined");
#endif
#ifdef RLIM_INFINITY
C(RLIM_INFINITY)
#else
puts("RLIM_INFINITY undefined");
#endif
#ifdef RUSAGE_SELF
C(RUSAGE_SELF)
#else
puts("RUSAGE_SELF undefined");
#endif
#ifdef RUSAGE_CHILDREN
C(RUSAGE_CHILDREN)
#else
puts("RUSAGE_CHILDREN undefined");
#endif
#ifdef RUSAGE_THREAD
C(RUSAGE_THREAD)
#else
puts("RUSAGE_THREAD undefined");
#endif
#ifdef WNOHANG
C(WNOHANG)
#else
puts("WNOHANG undefined");
#endif
#ifdef WUNTRACED
C(WUNTRACED)
#else
puts("WUNTRACED undefined");
#endif
#ifdef S_IFMT
C(S_IFMT)
#else
puts("S_IFMT undefined");
#endif
#ifdef S_IFREG
C(S_IFREG)
#else
puts("S_IFREG undefined");
#endif
#ifdef S_IFDIR
C(S_IFDIR)
#else
puts("S_IFDIR undefined");
#endif
#ifdef S_IFCHR
C(S_IFCHR)
#else
puts("S_IFCHR undefined");
#endif
#ifdef S_IFBLK
C(S_IFBLK)
#else
puts("S_IFBLK undefined");
#endif
#ifdef S_IFIFO
C(S_IFIFO)
#else
puts("S_IFIFO undefined");
#endif
#ifdef S_IFLNK
C(S_IFLNK)
#else
puts("S_IFLNK undefined");
#endif
#ifdef S_IFSOCK
C(S_IFSOCK)
#else
puts("S_IFSOCK undefined");
#endif
#ifdef PATH_MAX
C(PATH_MAX)
#else
puts("PATH_MAX undefined");
#endif
#ifdef NAME_MAX
C(NAME_MAX)
#else
puts("NAME_MAX undefined");
#endif
#ifdef MAXPATHLEN
C(MAXPATHLEN)
#else
puts("MAXPATHLEN undefined");
#endif
#ifdef IOV_MAX
C(IOV_MAX)
#else
puts("IOV_MAX undefined");
#endif
#ifdef RTLD_LAZY
C(RTLD_LAZY)
#else
puts("RTLD_LAZY undefined");
#endif
#ifdef RTLD_NOW
C(RTLD_NOW)
#else
puts("RTLD_NOW undefined");
#endif
#ifdef RTLD_LOCAL
C(RTLD_LOCAL)
#else
puts("RTLD_LOCAL undefined");
#endif
#ifdef RTLD_GLOBAL
C(RTLD_GLOBAL)
#else
puts("RTLD_GLOBAL undefined");
#endif
#ifdef RTLD_MEMBER
C(RTLD_MEMBER)
#else
puts("RTLD_MEMBER undefined");
#endif
#ifdef RTLD_NOLOAD
C(RTLD_NOLOAD)
#else
puts("RTLD_NOLOAD undefined");
#endif
#ifdef RTLD_NODELETE
C(RTLD_NODELETE)
#else
puts("RTLD_NODELETE undefined");
#endif
#ifdef TCSANOW
C(TCSANOW)
#else
puts("TCSANOW undefined");
#endif
#ifdef TCSADRAIN
C(TCSADRAIN)
#else
puts("TCSADRAIN undefined");
#endif
#ifdef TCSAFLUSH
C(TCSAFLUSH)
#else
puts("TCSAFLUSH undefined");
#endif
#ifdef TCIFLUSH
C(TCIFLUSH)
#else
puts("TCIFLUSH undefined");
#endif
#ifdef TCOFLUSH
C(TCOFLUSH)
#else
puts("TCOFLUSH undefined");
#endif
#ifdef TCIOFLUSH
C(TCIOFLUSH)
#else
puts("TCIOFLUSH undefined");
#endif
#ifdef TIOCGWINSZ
C(TIOCGWINSZ)
#else
puts("TIOCGWINSZ undefined");
#endif
#ifdef TIOCSWINSZ
C(TIOCSWINSZ)
#else
puts("TIOCSWINSZ undefined");
#endif
#ifdef FIONREAD
C(FIONREAD)
#else
puts("FIONREAD undefined");
#endif
#ifdef FIONBIO
C(FIONBIO)
#else
puts("FIONBIO undefined");
#endif
#ifdef TIOCSCTTY
C(TIOCSCTTY)
#else
puts("TIOCSCTTY undefined");
#endif
#ifdef NCCS
C(NCCS)
#else
puts("NCCS undefined");
#endif
#ifdef VINTR
C(VINTR)
#else
puts("VINTR undefined");
#endif
#ifdef VQUIT
C(VQUIT)
#else
puts("VQUIT undefined");
#endif
#ifdef VERASE
C(VERASE)
#else
puts("VERASE undefined");
#endif
#ifdef VKILL
C(VKILL)
#else
puts("VKILL undefined");
#endif
#ifdef VEOF
C(VEOF)
#else
puts("VEOF undefined");
#endif
#ifdef VEOL
C(VEOL)
#else
puts("VEOL undefined");
#endif
#ifdef VSTART
C(VSTART)
#else
puts("VSTART undefined");
#endif
#ifdef VSTOP
C(VSTOP)
#else
puts("VSTOP undefined");
#endif
#ifdef VSUSP
C(VSUSP)
#else
puts("VSUSP undefined");
#endif
#ifdef VMIN
C(VMIN)
#else
puts("VMIN undefined");
#endif
#ifdef VTIME
C(VTIME)
#else
puts("VTIME undefined");
#endif
#ifdef IGNBRK
C(IGNBRK)
#else
puts("IGNBRK undefined");
#endif
#ifdef BRKINT
C(BRKINT)
#else
puts("BRKINT undefined");
#endif
#ifdef IGNPAR
C(IGNPAR)
#else
puts("IGNPAR undefined");
#endif
#ifdef PARMRK
C(PARMRK)
#else
puts("PARMRK undefined");
#endif
#ifdef INPCK
C(INPCK)
#else
puts("INPCK undefined");
#endif
#ifdef ISTRIP
C(ISTRIP)
#else
puts("ISTRIP undefined");
#endif
#ifdef INLCR
C(INLCR)
#else
puts("INLCR undefined");
#endif
#ifdef IGNCR
C(IGNCR)
#else
puts("IGNCR undefined");
#endif
#ifdef ICRNL
C(ICRNL)
#else
puts("ICRNL undefined");
#endif
#ifdef IXON
C(IXON)
#else
puts("IXON undefined");
#endif
#ifdef IXOFF
C(IXOFF)
#else
puts("IXOFF undefined");
#endif
#ifdef IXANY
C(IXANY)
#else
puts("IXANY undefined");
#endif
#ifdef OPOST
C(OPOST)
#else
puts("OPOST undefined");
#endif
#ifdef ONLCR
C(ONLCR)
#else
puts("ONLCR undefined");
#endif
#ifdef ECHO
C(ECHO)
#else
puts("ECHO undefined");
#endif
#ifdef ECHOE
C(ECHOE)
#else
puts("ECHOE undefined");
#endif
#ifdef ECHOK
C(ECHOK)
#else
puts("ECHOK undefined");
#endif
#ifdef ECHONL
C(ECHONL)
#else
puts("ECHONL undefined");
#endif
#ifdef ICANON
C(ICANON)
#else
puts("ICANON undefined");
#endif
#ifdef IEXTEN
C(IEXTEN)
#else
puts("IEXTEN undefined");
#endif
#ifdef ISIG
C(ISIG)
#else
puts("ISIG undefined");
#endif
#ifdef NOFLSH
C(NOFLSH)
#else
puts("NOFLSH undefined");
#endif
#ifdef TOSTOP
C(TOSTOP)
#else
puts("TOSTOP undefined");
#endif
#ifdef CS8
C(CS8)
#else
puts("CS8 undefined");
#endif
#ifdef CSIZE
C(CSIZE)
#else
puts("CSIZE undefined");
#endif
#ifdef PARENB
C(PARENB)
#else
puts("PARENB undefined");
#endif
#ifdef CREAD
C(CREAD)
#else
puts("CREAD undefined");
#endif
#ifdef CLOCAL
C(CLOCAL)
#else
puts("CLOCAL undefined");
#endif
#ifdef PTHREAD_STACK_MIN
C(PTHREAD_STACK_MIN)
#else
puts("PTHREAD_STACK_MIN undefined");
#endif
#ifdef PTHREAD_CREATE_DETACHED
C(PTHREAD_CREATE_DETACHED)
#else
puts("PTHREAD_CREATE_DETACHED undefined");
#endif
#ifdef PTHREAD_CREATE_JOINABLE
C(PTHREAD_CREATE_JOINABLE)
#else
puts("PTHREAD_CREATE_JOINABLE undefined");
#endif
#ifdef PTHREAD_CANCEL_ENABLE
C(PTHREAD_CANCEL_ENABLE)
#else
puts("PTHREAD_CANCEL_ENABLE undefined");
#endif
#ifdef PTHREAD_CANCEL_DISABLE
C(PTHREAD_CANCEL_DISABLE)
#else
puts("PTHREAD_CANCEL_DISABLE undefined");
#endif
#ifdef LOCK_SH
C(LOCK_SH)
#else
puts("LOCK_SH undefined");
#endif
#ifdef LOCK_EX
C(LOCK_EX)
#else
puts("LOCK_EX undefined");
#endif
#ifdef LOCK_NB
C(LOCK_NB)
#else
puts("LOCK_NB undefined");
#endif
#ifdef LOCK_UN
C(LOCK_UN)
#else
puts("LOCK_UN undefined");
#endif
T(time_t)
T(suseconds_t)
T(off_t)
T(off64_t)
T(ino_t)
T(ino64_t)
T(dev_t)
T(dev64_t)
T(mode_t)
T(nlink_t)
T(uid_t)
T(gid_t)
T(pid_t)
T(blksize_t)
T(blkcnt_t)
T(socklen_t)
T(sa_family_t)
T(clock_t)
T(clockid_t)
T(nfds_t)
T(rlim_t)
T(wchar_t)
T(cc_t)
T(tcflag_t)
T(speed_t)
T(pthread_key_t)
T(pthread_t)
T(ssize_t)
T(in_port_t)
S(struct timespec)
S(struct timeval)
S(struct stat)
S(struct stat64)
S(struct dirent)
S(struct termios)
S(struct winsize)
S(struct pollfd)
S(struct sigaction)
S(sigset_t)
S(siginfo_t)
S(stack_t)
S(struct iovec)
S(struct msghdr)
S(struct cmsghdr)
S(struct sockaddr)
S(struct sockaddr_in)
S(struct sockaddr_in6)
S(struct sockaddr_un)
S(struct sockaddr_storage)
S(struct addrinfo)
S(struct rlimit)
S(struct rusage)
S(struct utsname)
S(struct flock)
S(struct linger)
S(pthread_mutex_t)
S(pthread_cond_t)
S(pthread_attr_t)
S(pthread_rwlock_t)
S(sem_t)
S(pthread_once_t)
S(pthread_condattr_t)
S(long double)
O(struct stat,st_dev)
O(struct stat,st_ino)
O(struct stat,st_mode)
O(struct stat,st_nlink)
O(struct stat,st_flag)
O(struct stat,st_uid)
O(struct stat,st_gid)
O(struct stat,st_rdev)
O(struct stat,st_size)
O(struct stat,st_atim)
O(struct stat,st_mtim)
O(struct stat,st_ctim)
O(struct stat,st_blksize)
O(struct stat,st_blocks)
O(struct stat64,st_dev)
O(struct stat64,st_ino)
O(struct stat64,st_mode)
O(struct stat64,st_nlink)
O(struct stat64,st_uid)
O(struct stat64,st_gid)
O(struct stat64,st_rdev)
O(struct stat64,st_ssize)
O(struct stat64,st_blksize)
O(struct stat64,st_blocks)
O(struct stat64,st_atim)
O(struct stat64,st_mtim)
O(struct stat64,st_ctim)
O(struct stat64,st_size)
O(struct dirent,d_offset)
O(struct dirent,d_ino)
O(struct dirent,d_reclen)
O(struct dirent,d_namlen)
O(struct dirent,d_name)
O(struct timespec,tv_sec)
O(struct timespec,tv_nsec)
O(struct timeval,tv_sec)
O(struct timeval,tv_usec)
O(struct termios,c_iflag)
O(struct termios,c_oflag)
O(struct termios,c_cflag)
O(struct termios,c_lflag)
O(struct termios,c_cc)
O(struct winsize,ws_row)
O(struct winsize,ws_col)
O(struct winsize,ws_xpixel)
O(struct winsize,ws_ypixel)
O(struct pollfd,fd)
O(struct pollfd,events)
O(struct pollfd,revents)
O(struct sigaction,sa_handler)
O(struct sigaction,sa_mask)
O(struct sigaction,sa_flags)
O(siginfo_t,si_signo)
O(siginfo_t,si_errno)
O(siginfo_t,si_code)
O(siginfo_t,si_pid)
O(siginfo_t,si_uid)
O(siginfo_t,si_status)
O(siginfo_t,si_addr)
O(struct msghdr,msg_name)
O(struct msghdr,msg_namelen)
O(struct msghdr,msg_iov)
O(struct msghdr,msg_iovlen)
O(struct msghdr,msg_control)
O(struct msghdr,msg_controllen)
O(struct msghdr,msg_flags)
O(struct cmsghdr,cmsg_len)
O(struct cmsghdr,cmsg_level)
O(struct cmsghdr,cmsg_type)
O(struct sockaddr,sa_len)
O(struct sockaddr,sa_family)
O(struct sockaddr,sa_data)
O(struct sockaddr_in,sin_len)
O(struct sockaddr_in,sin_family)
O(struct sockaddr_in,sin_port)
O(struct sockaddr_in,sin_addr)
O(struct sockaddr_in6,sin6_len)
O(struct sockaddr_in6,sin6_family)
O(struct sockaddr_in6,sin6_port)
O(struct sockaddr_in6,sin6_flowinfo)
O(struct sockaddr_in6,sin6_addr)
O(struct sockaddr_in6,sin6_scope_id)
O(struct sockaddr_un,sun_len)
O(struct sockaddr_un,sun_family)
O(struct sockaddr_un,sun_path)
O(struct addrinfo,ai_flags)
O(struct addrinfo,ai_family)
O(struct addrinfo,ai_socktype)
O(struct addrinfo,ai_protocol)
O(struct addrinfo,ai_addrlen)
O(struct addrinfo,ai_canonname)
O(struct addrinfo,ai_addr)
O(struct addrinfo,ai_next)
O(struct utsname,sysname)
O(struct utsname,nodename)
O(struct utsname,release)
O(struct utsname,version)
O(struct utsname,machine)
O(struct flock,l_type)
O(struct flock,l_whence)
O(struct flock,l_start)
O(struct flock,l_len)
O(struct flock,l_sysid)
O(struct flock,l_pid)
O(struct flock,l_vfs)
return 0;}
