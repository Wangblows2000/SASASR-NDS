#include <w192/msl.h>

typedef struct {
    void (*stdio_exit)(void);
    u32 _4;
    s32 count;
} UnkExit_020e0684;

extern UnkExit_020e0684 data_0212c8f4;
extern void (*data_0212c904[])(void);

s32 func_020e0d48(W192File *f);
void func_020e95ac(void);

#pragma thumb on
void func_020e0684(void) {
    W192_Begin(0);
    while (data_0212c8f4.count > 0) {
        data_0212c904[--data_0212c8f4.count]();
    }
    W192_End(0);
    if (data_0212c8f4.stdio_exit != NULL) {
        data_0212c8f4.stdio_exit();
        data_0212c8f4.stdio_exit = NULL;
    }
    func_020e0d48(NULL);
    func_020e95ac();
}
#pragma thumb reset
