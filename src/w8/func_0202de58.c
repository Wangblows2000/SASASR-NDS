#include <nitro/types.h>

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
} UnkEnt_0202de58;

typedef struct {
    s32 cur;
    u8 pad4[8];
    UnkEnt_0202de58 *tab;
} UnkStruct_027e0094_0202de58;

typedef struct {
    u8 pad0[0xdc];
    u8 fdc[0xf1 - 0xdc];
    u8 ff1[1];
} UnkSnd_0202de58;

typedef struct {
    u8 pad0[0x174];
    UnkSnd_0202de58 snd;
} UnkGlob_0202de58;

typedef struct {
    u8 pad0[0x83c];
    s32 f83c;
    u8 pad840[0x84c - 0x840];
    s32 f84c;
} UnkStruct_0202de58;

extern UnkGlob_0202de58 *data_027e0064;
extern UnkStruct_027e0094_0202de58 *data_027e0094;

void func_020132d4(void *, s32);
void func_02015130(void *, void *, u8);
void func_02015100(void *, void *);

#pragma thumb on
static inline void setn_0202de58(UnkSnd_0202de58 *s, s32 n)
{
    func_02015130(s, s->ff1, n);
}

static inline void inc_0202de58(UnkSnd_0202de58 *s)
{
    func_02015100(s, s->fdc);
}

void func_0202de58(UnkStruct_0202de58 *o)
{
    s32 i;
    UnkEnt_0202de58 *e;
    if (o->f84c >= 3) {
        func_020132d4(&data_027e0064->snd, 0x1c);
    }
    if (o->f83c == 0x13 && o->f84c >= 2) {
        e = &data_027e0094->tab[data_027e0094->cur];
        if (e->f18 == 3 && e->f1c == 1) {
            func_020132d4(&data_027e0064->snd, 0x31);
        }
    }
    setn_0202de58(&data_027e0064->snd, o->f84c);
    for (i = 0; i < o->f84c; i++) {
        inc_0202de58(&data_027e0064->snd);
    }
}
#pragma thumb reset
