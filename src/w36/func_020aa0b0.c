#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 type;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    void *buf;
    s32 bufSize;
    s32 f20;
    s32 f24;
    u8 pad28[0x140 - 0x28];
    s32 f140;
    s32 f144;
    u8 pad148[0x154 - 0x148];
} Msg_020aa0b0;

extern char data_021110dc[];

void *func_0209c67c(u32 size);
void func_020abe88(void *p, const char *msg);
void func_020e12e0(void *dst, int v, u32 n);

int func_020aa0b0(void *p, Msg_020aa0b0 **out, s32 type) {
    Msg_020aa0b0 *m = func_0209c67c(sizeof(Msg_020aa0b0));
    if (m == 0) {
        func_020abe88(p, data_021110dc);
        return 1;
    }
    func_020e12e0(m, 0, sizeof(Msg_020aa0b0));
    m->type = type;
    m->f4 = -1;
    m->f8 = 0;
    m->f10 = 0;
    m->f14 = 0;
    m->fc = 0;
    m->f20 = 0;
    m->f24 = 0;
    m->bufSize = 0x1000;
    m->buf = func_0209c67c(0x1001);
    if (m->buf == 0) {
        func_020abe88(p, data_021110dc);
        return 1;
    }
    m->f140 = 0;
    m->f144 = 0;
    *out = m;
    return 0;
}

#pragma thumb reset
