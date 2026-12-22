#include <nitro/types.h>

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    s16 *f4;
    u32 f8;
    vu32 fc;
    u32 f10;
    void *f14;
    vu32 f18;
    u32 f1c;
    u32 f20;
    volatile u64 f24;
    u64 f2c;
} Player_0203cb18;

typedef struct {
    u8 pad0[0x11];
    u8 b11;
} Fade_0203cb18;

typedef struct {
    u8 pad0[0x4c];
    u8 b4c;
} G18_0203cb18;

typedef struct {
    u8 data[0x48];
} File_0203cb18;

extern Player_0203cb18 data_021151f0;
extern u8 data_02115224[];
extern G18_0203cb18 *data_02114f18;
extern void *data_021151ec;
extern Fade_0203cb18 *data_021151c4;

void func_020cb280(File_0203cb18 *f);
BOOL func_020cb61c(File_0203cb18 *f, const char *path);
void func_020cb3b8(File_0203cb18 *f);
void *func_0205f468(File_0203cb18 *f, s32 n);
u32 func_0205f5a0(void *mv);
u32 func_0205f5b8(void *mv);
u32 func_0205f570(void *mv);
u32 func_0205f588(void *mv);
BOOL func_0205f5d0(void *mv);
void func_0205f5f4(void *mv);
u32 func_0205f660(void *mv);
void func_0205f678(void *mv, s16 *buf);
void func_0205f63c(void *mv);
void func_0205f618(void *mv, u32 vram, u32 a, u32 b);
void func_0205f550(void *mv);
void *func_02038338(u32 size);
void func_02038350(void *p);
void func_020e12e0(void *p, s32 v, u32 n);
void func_020d7ef0(void *alarm);
u64 func_020d7dd8(void);
void func_020d8008(void *alarm, u64 start, u64 period, void (*cb)(void *), void *arg);
void func_020d8054(void *alarm);
void func_0203d21c(void *arg);
void func_0203d1a4(void *arg);
void func_020d90d8(s32 a, s32 b, s32 c, s32 d);
void func_020d90bc(s32 a, s32 b, s32 c, s32 d);
void func_020d9154(s32 a, s32 b);
void func_020d94a4(s32 a);
void func_020da6fc(s32 a, s32 b, s32 c);
void func_020d7494(void);
void func_020d7510(void *p, u32 n);
void func_020d913c(s32 a, s32 b);
void func_020d91b4(s32 ch, s32 fmt, void *data, s32 loop, s32 loopStart, u32 loopLen, s32 vol, s32 shift, u32 timer, s32 pan);
void func_020d9118(s32 no, u32 tick, u32 period, void (*cb)(void *), void *arg);
u32 func_020d70c4(void);
void func_020371b4(G18_0203cb18 *g);
BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
void func_0203c2a8(Fade_0203cb18 *f, u32 col, s32 a, s32 b);
void func_0203d634(void);
void func_0203f258(void *p);

#pragma thumb on

static inline u16 ReadKeys_0203cb18(void)
{
    u16 k = (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff);
    return (u16)(k & ~((k & 0x40) << 1) & ~((k & 0x20) >> 1));
}

static inline BOOL Check_0203cb18(void)
{
    G18_0203cb18 *g = data_02114f18;
    if (!func_0203c8f8(data_021151ec)) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    return g->b4c;
}

static inline BOOL SndOn_0203cb18(void)
{
    return (func_020d70c4() & 0x40000000) || (func_020d70c4() & 0x80000000);
}

static inline void Stop_0203cb18(void)
{
    func_020d90d8(1, 0, 1, 0);
    func_020d9154(1, 0);
    func_020d94a4(1);
}

void func_0203cb18(const char *path)
{
    File_0203cb18 file;
    u32 w;
    u8 started;
    u16 prevKeys;
    u8 skipping;
    void *mv;
    u32 decoded;
    u32 total;
    u32 spf;
    u8 waitFlag;
    u64 n;
    s32 j;
    u32 spf64;
    u32 spf2;
    s32 th;
    s32 frame;
    u32 q;
    u32 timer;
    u32 x;
    u16 keys;
    u32 i;

    started = 0;
    prevKeys = ReadKeys_0203cb18();
    skipping = 0;
    func_020cb280(&file);
    if (!func_020cb61c(&file, path)) {
        return;
    }
    mv = func_0205f468(&file, 6);
    if (mv == 0) {
        return;
    }
    decoded = 0;
    frame = 0;
    total = func_0205f5a0(mv);
    spf = func_0205f5b8(mv);
    {
        u64 rate = 0xffb0ffULL / (0xffb0ffULL / func_0205f570(mv));
        q = (u32)((rate << 24) / ((u64)spf * func_0205f588(mv)));
    }
    data_021151f0.f1c = 7 * (q + 1);
    data_021151f0.f4 = func_02038338(data_021151f0.f1c * spf * 2);
    func_020e12e0(data_021151f0.f4, 0, data_021151f0.f1c * spf * 2);
    data_021151f0.f20 = 0;
    data_021151f0.f2c = 0;
    data_021151f0.f10 = 0;
    data_021151f0.fc = 1;
    waitFlag = 0;
    data_021151f0.f8 = 0;
    func_020d7ef0(data_02115224);
    {
        u64 tick = func_020d7dd8();
        u32 period = (u32)((((1000000ULL << 24) / func_0205f588(mv)) * 0x82eaULL >> 6) / 1000);
        func_020d8008(data_02115224, tick + 5, period, func_0203d21c, 0);
    }
    if (func_0205f5d0(mv)) {
        spf64 = spf >> 6;
        spf2 = spf << 1;
        th = (q + 1) * 3;
        do {
            if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
                if (started) {
                    Stop_0203cb18();
                }
                func_020da6fc(0xc, 0, 0);
                if (started) {
                    func_020e12e0(data_021151f0.f4, 0, data_021151f0.f1c * spf * 2);
                    func_020d7494();
                    if (data_021151f0.f2c > data_021151f0.f24) {
                        data_021151f0.f2c -= data_021151f0.f24;
                    } else {
                        data_021151f0.f2c = 0;
                    }
                    data_021151f0.f24 = 0;
                    data_021151f0.f20 = (u32)data_021151f0.f2c * spf;
                    if (data_021151f0.f20 == data_021151f0.f1c * spf) {
                        data_021151f0.f20 = 0;
                    }
                    timer = 0xffb0ff / func_0205f570(mv);
                    x = spf64 * (timer << 1);
                    func_020d7510(data_021151f0.f4, data_021151f0.f1c * spf * 2);
                    func_020d913c(1, 0);
                    func_020d91b4(0, 1, data_021151f0.f4, 1, 0, (data_021151f0.f1c * spf) >> 1, 0x7f, 0, timer, 0x40);
                    func_020d9118(0, x, x, func_0203d1a4, 0);
                    func_020d90bc(1, 0, 1, 0);
                    func_020d94a4(1);
                }
            }
            func_0205f5f4(mv);
            decoded++;
            if (SndOn_0203cb18() && func_0205f570(mv)) {
                n = func_0205f660(mv);
                j = 0;
                if (j < n) {
                    w = data_021151f0.f20;
                    do {
                        if (started) {
                            while ((u64)data_021151f0.f1c - (data_021151f0.f2c - data_021151f0.f24) == 0) {
                            }
                        }
                        func_0205f678(mv, data_021151f0.f4 + w);
                        func_020d7510(data_021151f0.f4 + data_021151f0.f20, spf2);
                        w = data_021151f0.f20 = data_021151f0.f20 + spf;
                        if (w == data_021151f0.f1c * spf) {
                            w = data_021151f0.f20 = 0;
                        }
                        (data_021151f0.f2c)++;
                        j++;
                    } while (j < n);
                }
                if (!started && decoded >= 6) {
                    timer = 0xffb0ff / func_0205f570(mv);
                    x = spf64 * (timer << 1);
                    func_020d7510(data_021151f0.f4, data_021151f0.f1c * spf * 2);
                    started = 1;
                    func_020d913c(1, 0);
                    func_020d91b4(0, 1, data_021151f0.f4, 1, 0, (data_021151f0.f1c * spf) >> 1, 0x7f, 0, timer, 0x40);
                    func_020d9118(0, x, x, func_0203d1a4, 0);
                    func_020d90bc(1, 0, 1, 0);
                    func_020d94a4(1);
                }
            }
            if (decoded >= 6 || !func_0205f570(mv)) {
                s32 diff = (s32)(data_021151f0.f2c - data_021151f0.f24);
                if (data_021151f0.b1 || (diff <= th && !waitFlag && func_0205f570(mv))) {
                    func_0205f63c(mv);
                    waitFlag = 1;
                } else {
                    while (data_021151f0.fc == 0) {
                    }
                    while (data_021151f0.f18 != 1) {
                    }
                    data_021151f0.f18 = 0;
                    func_0205f618(mv, data_021151f0.f10 == 0 ? 0x06820000 : 0x06800000, 0x100, 0);
                    waitFlag = 0;
                    data_021151f0.fc = 0;
                }
            }
            keys = ReadKeys_0203cb18();
            func_020371b4(data_02114f18);
            if (keys != prevKeys || Check_0203cb18()) {
                prevKeys = keys;
                if (data_021151f0.b1 == 0 && ((keys & 1) || (keys & 8) || Check_0203cb18())) {
                    if (data_021151c4->b11 == 0 && !skipping) {
                        data_021151f0.f8 = 0x1e;
                        skipping = 1;
                        func_0203c2a8(data_021151c4, 0x7fff, 0x1f, skipping << 12);
                    }
                }
            }
            if (++frame == total) {
                break;
            }
            if (frame == 3) {
                func_0203c2a8(data_021151c4, 0x7fff, 0, 0x2000);
            }
            if (frame == total - 0x1e) {
                func_0203c2a8(data_021151c4, 0x7fff, 0x1f, 0x1000);
            }
            if (skipping) {
                if (data_021151f0.f8 == 0) {
                    break;
                }
                data_021151f0.f8--;
            }
        } while (func_0205f5d0(mv));
    }
    if (!skipping) {
        for (i = 0; i < 5; i++) {
            while (data_021151f0.fc == 0) {
            }
            while (data_021151f0.f18 != 1) {
            }
            data_021151f0.f18 = 0;
            func_0205f618(mv, data_021151f0.f10 == 0 ? 0x06820000 : 0x06800000, 0x100, 0);
            data_021151f0.fc = 0;
        }
    }
    if (SndOn_0203cb18() && started == 1) {
        Stop_0203cb18();
    }
    func_020d8054(data_02115224);
    func_02038350(data_021151f0.f4);
    func_0205f550(mv);
    func_020cb3b8(&file);
    *(vu32 *)0x04001000 &= 0xffffe0ff;
    if (data_021151f0.f14) {
        func_0203d634();
        func_0203f258(data_021151f0.f14);
        data_021151f0.f14 = 0;
    }
}

#pragma thumb reset
