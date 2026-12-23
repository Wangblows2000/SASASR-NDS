#include <w192/msl.h>

typedef struct {
    void (*stdio_exit)(void);
    u32 _4;
    s32 count;
} UnkExit_020e0684;

extern UnkExit_020e0684 __console_exit;
extern void (*__atexit_funcs[])(void);

s32 fflush(W192File *f);
void _ExitProcess(void);

#pragma thumb on
void __exit(void) {
    W192_Begin(0);
    while (__console_exit.count > 0) {
        __atexit_funcs[--__console_exit.count]();
    }
    W192_End(0);
    if (__console_exit.stdio_exit != NULL) {
        __console_exit.stdio_exit();
        __console_exit.stdio_exit = NULL;
    }
    fflush(NULL);
    _ExitProcess();
}
#pragma thumb reset
