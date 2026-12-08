#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020c6fc8(W44Strm *s, void *arg);
void func_020d90bc(u32 chMask, u32 a, u32 alarmMask, u32 b);

void func_020c7064(W44Strm *s) {
    if (s->flags.started) {
        while (s->curBlock != 0) {
            u32 old = func_020d83fc();
            func_020c6fc8(s, (void *)1);
            func_020d8410(old);
        }
        func_020d90bc(s->chMask, 0, 1 << s->alarm, 0);
    }
}

#pragma thumb reset
