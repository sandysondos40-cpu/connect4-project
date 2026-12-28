#ifndef COLORS_H
#define COLORS_H

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

static inline int enable_console_colors(void) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (console == INVALID_HANDLE_VALUE)
        return 0;

    if (!GetConsoleMode(console, &mode))
        return 0;

    if (!SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        return 0;

    SetConsoleOutputCP(CP_UTF8);
    return 1;
}
#else
static inline int enable_console_colors(void) {
    return 1;
}
#endif

#define red     "\033[31m"
#define green   "\033[32m"
#define yellow  "\033[33m"
#define blue    "\033[34m"
#define magenta "\033[35m"
#define cyan    "\033[36m"
#define white   "\033[37m"
#define COLOR_RESET "\033[0m"
#define bold    "\033[1m"
#define underline "\033[4m"
#define softorange "\033[38;5;208m"
#define coolcyan "\033[38;5;117m"
#define mint "\033[38;5;84m"
#define bright_red "\033[91m"
#define bright_green "\033[92m"
#define bright_yellow "\033[93m"
#define bright_blue "\033[94m"
#define bright_magenta "\033[95m"
#define bright_cyan "\033[96m"
#define gray "\033[90m"
#define bold_white "\033[1;37m"
#endif