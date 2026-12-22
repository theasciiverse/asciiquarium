/* Asciiverse, Windows only: no password database. getpwuid() and
   getpwnam() answer with the Windows user: %USERNAME% as the name and
   %USERPROFILE% as the home folder (or nothing, when neither is set), so
   games that ask the database who is playing get the Windows login name,
   as they would get the Unix one. */
#ifndef AV_PWD_H
#define AV_PWD_H
#include <stdlib.h>
struct passwd {
	char *pw_name;
	char *pw_passwd;
	int pw_uid;
	int pw_gid;
	char *pw_gecos;
	char *pw_dir;
	char *pw_shell;
};
static struct passwd *av_win_passwd(void)
{
	static struct passwd pw;
	char *name = getenv("USERNAME"), *home = getenv("USERPROFILE");

	if (name == NULL || *name == '\0')
		return 0;
	pw.pw_name = name;
	pw.pw_passwd = "";
	pw.pw_gecos = name;
	pw.pw_dir = home != NULL ? home : "";
	pw.pw_shell = "";
	return &pw;
}
#define getpwuid(uid) av_win_passwd()
#define getpwnam(name) av_win_passwd()
#endif
