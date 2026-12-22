/* Asciiverse, Windows only: PDCurses' curses.h, plus what ncurses has and
   PDCurses does not. getch() is a macro in PDCurses, so code that takes
   its address (a pointer to the key reader) gets a real function. */
#ifndef AV_CURSES_H
#define AV_CURSES_H
#include_next <curses.h>
#undef getch
static inline int av_getch(void) { return wgetch(stdscr); }
#define getch av_getch
/* no Esc delay to set: PDCurses reads the console's keys, not bytes */
static int av_escdelay;
#define ESCDELAY av_escdelay
#define set_escdelay(ms) (av_escdelay = (ms), 0)
#endif
