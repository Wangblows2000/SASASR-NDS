#include <nitro/types.h>

typedef struct {
    u8 pad0[0x28];
    s32 fmt;
    int active : 1;
    u32 blkSize;
    u32 interval;
    void *cb;
    void *arg;
    u32 f40;
    u32 f44;
    s32 alarm;
    u8 pad4c[4];
    s32 numCh;
    u8 ch[4];
} UnkStrm_020c6d58;

typedef struct {
    void *buf;
    u32 f4;
} UnkChBuf_020c6d58;

extern UnkChBuf_020c6d58 data_02126cd8[];
extern u8 data_02126c8c[];

void func_020c6ea4(UnkStrm_020c6d58 *s);
s32 func_020c6654(void);
void func_020d91b4(s32 ch, s32 fmt, void *data, s32 loop, s32 a, u32 len, u8 vol, s32 b, u32 timer, s32 pan);
void func_020d9118(s32 alarm, u32 a, u32 b, void (*cb)(void *), void *arg);
void func_020c6fbc(void *arg);
void func_020c0224(void *list, void *obj);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020c6fc8(UnkStrm_020c6d58 *s, s32 a);

#pragma thumb on
BOOL func_020c6d58(UnkStrm_020c6d58 *s, s32 fmt, u8 *buf, u32 bufSize, u32 rate, u32 interval, void *cb, void *arg)
{
    u32 period;
    u32 len;
    s32 i;
    u32 e;

    if (s->active) {
        func_020c6ea4(s);
    }
    len = bufSize / (s->numCh * (interval << 5));
    s->blkSize = len * interval << 5;
    len = s->blkSize;
    if (fmt == 1) {
        len >>= 1;
    }
    period = (rate * len) / interval;
    s->alarm = func_020c6654();
    if (s->alarm < 0) {
        return FALSE;
    }
    for (i = 0; i < s->numCh; i++) {
        u32 ch = s->ch[i];
        data_02126cd8[ch].buf = buf + s->blkSize * i;
        data_02126cd8[ch].f4 = 0;
        func_020d91b4(ch, fmt, data_02126cd8[ch].buf, 1, 0, s->blkSize >> 2, 0x7f, 0, rate << 5, 0x40);
    }
    func_020d9118(s->alarm, period, period, func_020c6fbc, s);
    func_020c0224(data_02126c8c, s);
    s->fmt = fmt;
    s->interval = interval;
    s->cb = cb;
    s->arg = arg;
    s->f40 = 0;
    s->f44 = 0;
    s->active = 1;
    e = func_020d83fc();
    s->interval = 1;
    func_020c6fc8(s, 0);
    s->interval = interval;
    func_020d8410(e);
    return TRUE;
}
#pragma thumb reset
