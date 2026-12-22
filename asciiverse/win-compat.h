/* Asciiverse: what the Windows build needs from POSIX and MinGW's C
 * library does not have. Included before every source file on Windows
 * (-include, asciiverse/build-windows.sh), with asciiverse/win/ on the
 * include path for the Unix-only headers (pwd.h, netinet/in.h) and
 * asciiverse/win-curses/ before PDCurses for curses.h.
 *
 * wcwidth(), the columns a character takes in the console: -1 for
 * control characters, 0 for combining marks and other zero-width ones, 2
 * for East Asian wide and fullwidth ones, 1 for the rest. The ranges are
 * the main blocks of Markus Kuhn's public-domain mk_wcwidth(), shortened:
 * the stories are mostly Latin text. */
#ifndef AV_WIN_COMPAT_H
#define AV_WIN_COMPAT_H
#ifdef _WIN32
#include <string.h>
#include <time.h>
#include <wchar.h>

static inline int av_wcwidth(unsigned long c)
{
    if (c == 0)
        return 0;
    if (c < 32 || (c >= 0x7f && c < 0xa0))
        return -1;
    if ((c >= 0x0300 && c <= 0x036f) || (c >= 0x0483 && c <= 0x0489) ||
        (c >= 0x0591 && c <= 0x05bd) || (c >= 0x0610 && c <= 0x061a) ||
        (c >= 0x064b && c <= 0x065f) || (c >= 0x0e31 && c <= 0x0e3a) ||
        (c >= 0x1ab0 && c <= 0x1aff) || (c >= 0x1dc0 && c <= 0x1dff) ||
        (c >= 0x200b && c <= 0x200f) || (c >= 0x20d0 && c <= 0x20ff) ||
        (c >= 0xfe00 && c <= 0xfe0f) || (c >= 0xfe20 && c <= 0xfe2f) ||
        c == 0xfeff)
        return 0;
    if ((c >= 0x1100 && c <= 0x115f) || c == 0x2329 || c == 0x232a ||
        (c >= 0x2e80 && c <= 0xa4cf && c != 0x303f) ||
        (c >= 0xac00 && c <= 0xd7a3) || (c >= 0xf900 && c <= 0xfaff) ||
        (c >= 0xfe30 && c <= 0xfe6f) || (c >= 0xff00 && c <= 0xff60) ||
        (c >= 0xffe0 && c <= 0xffe6) || (c >= 0x1f300 && c <= 0x1f64f) ||
        (c >= 0x1f900 && c <= 0x1f9ff) || (c >= 0x20000 && c <= 0x3fffd))
        return 2;
    return 1;
}
#define wcwidth(c) av_wcwidth((unsigned long)(c))

/* the columns of the first n characters of s; -1 if one is a control */
static inline int av_wcswidth(const wchar_t *s, size_t n)
{
    int w = 0;
    for (; n > 0 && *s; s++, n--) {
        int c = av_wcwidth((unsigned long)*s);
        if (c < 0)
            return -1;
        w += c;
    }
    return w;
}
#define wcswidth(s, n) av_wcswidth((s), (n))

/* the reentrant time calls, as the C library's _s ones (arguments swapped) */
static inline struct tm *av_gmtime_r(const time_t *t, struct tm *tm)
{
    return gmtime_s(tm, t) == 0 ? tm : NULL;
}
static inline struct tm *av_localtime_r(const time_t *t, struct tm *tm)
{
    return localtime_s(tm, t) == 0 ? tm : NULL;
}
#define gmtime_r av_gmtime_r
#define localtime_r av_localtime_r
#define timegm _mkgmtime
#define bzero(p, n) memset((p), 0, (n))

#include <stdlib.h>
static inline char *av_strndup(const char *s, size_t n)
{
    size_t len = strnlen(s, n);
    char *d = (char *)malloc(len + 1);
    if (d) {
        memcpy(d, s, len);
        d[len] = '\0';
    }
    return d;
}
#define strndup av_strndup
#define setenv(name, value, overwrite) _putenv_s((name), (value))

/* the full path of a file, allocated when resolved is NULL (as realpath()
   with NULL); unlike realpath(), the file need not exist */
#include <direct.h>
#define realpath(path, resolved) _fullpath((resolved), (path), _MAX_PATH)

/* mkdir() takes no mode on Windows: with one argument or two, the mode
   is dropped; file modes are not Windows' (fchmod() does nothing) */
#include <io.h>
#include <direct.h>
#define AV_MKDIR_PICK(_1, _2, name, ...) name
#define AV_MKDIR1(path) _mkdir(path)
#define AV_MKDIR2(path, mode) _mkdir(path)
#define mkdir(...) AV_MKDIR_PICK(__VA_ARGS__, AV_MKDIR2, AV_MKDIR1, 0)(__VA_ARGS__)
#define fchmod(fd, mode) 0

/* sleep() and usleep() are in MinGW's <unistd.h> */
#include <unistd.h>

/* the 48-bit generator of drand48() and friends, as POSIX defines it, so
   a seeded game plays the same numbers as on Unix */
static unsigned long long av_rand48_x = 0x1234ABCD330EULL;
static inline void av_srand48(long seed)
{
    av_rand48_x = ((unsigned long long)(unsigned long)seed << 16) | 0x330E;
}
static inline unsigned long long av_rand48_next(void)
{
    av_rand48_x = (av_rand48_x * 0x5DEECE66DULL + 0xB) & 0xFFFFFFFFFFFFULL;
    return av_rand48_x;
}
static inline double av_drand48(void)
{
    return (double)av_rand48_next() / 281474976710656.0;
}
static inline long av_lrand48(void)
{
    return (long)(av_rand48_next() >> 17);
}
#define srand48(s) av_srand48((long)(s))
#define drand48() av_drand48()
#define lrand48() av_lrand48()

/* BSD random numbers */
#define srandom(s) srand((unsigned)(s))
#define random() ((long)((rand() << 15) ^ rand()))

/* signals Windows does not have: Ctrl-Break stands in for SIGQUIT; for
   the rest signal() fails harmlessly with EINVAL */
#include <signal.h>
#ifndef SIGQUIT
#define SIGQUIT SIGBREAK
#endif
#ifndef SIGHUP
#define SIGHUP 1
#endif
#ifndef SIGPIPE
#define SIGPIPE 13
#endif
#ifndef SIGALRM
#define SIGALRM 14
#endif
#ifndef SIGTSTP
#define SIGTSTP 18
#endif
#ifndef SIGCONT
#define SIGCONT 19
#endif
#ifndef SIGWINCH
#define SIGWINCH 28
#endif

/* one user, no ids */
#include <sys/types.h>
typedef int uid_t;
typedef int gid_t;
#define getuid() 0
#define geteuid() 0
#define getgid() 0
#define getegid() 0
#define setuid(u) 0
#define setgid(g) 0
#endif
#endif
