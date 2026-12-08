#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

void func_020d90d8(u32 chMask, u32 a, u32 alarmMask, u32 b);
void func_020dabbc(void *cb);
void func_020dabcc(void *cb);
u32 func_020d95f0(void);
void func_020d94a4(u32 flags);
void func_020d95ac(u32 old);
void func_020c6f9c(W44Strm *s);

void func_020c6f4c(W44Strm *s) {
    if (s->flags.started) {
        u32 old;
        func_020d90d8(s->chMask, 0, 1 << s->alarm, 0);
        func_020dabbc(&s->func0);
        func_020dabcc(&s->func1);
        s->flags.started = 0;
        old = func_020d95f0();
        func_020d94a4(1);
        func_020d95ac(old);
    }
    func_020c6f9c(s);
}

#pragma thumb reset
