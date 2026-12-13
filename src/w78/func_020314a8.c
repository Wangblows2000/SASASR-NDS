#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[4]; u8 b4; u8 b5; u8 pad6[0x10 - 6]; u8 b10; } UnkSnd_020314a8;
typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[4];
    UnkSnd_020314a8 *f54;
    u8 pad58[0x78d - 0x58];
    u8 b78d;
    u8 b78e;
    u8 pad78f[0x7b0 - 0x78f];
    s32 f7b0;
    u32 f7b4;
} UnkObj_020314a8;
typedef struct { u8 pad[0x10]; u8 b10; } UnkG_021151c4;
extern void *data_027e018c;
extern u32 data_02106c38[];
extern u8 *data_027e0188;
extern u8 *data_027e0060;
extern UnkG_021151c4 *data_021151c4;
s32 func_0203ff08(void);
BOOL func_02007294(void *, u32, u32);
void func_020077dc(void *, s32);
void func_02040414(u32);
s32 func_020403e4(void);
s32 func_0203fee0(s32);
s32 func_0203ff14(void);
BOOL func_020072f8(void *);
void func_02041254(s32);
void func_02008e88(UnkSnd_020314a8 *);
void func_02008f88(UnkSnd_020314a8 *);
void func_020d8504(s32);
s32 func_02042fb8(void *);

static inline BOOL Try_020314a8(UnkObj_020314a8 *o, s32 lvl, u32 a, u32 b) {
    if (o->f7b0 < lvl && func_02007294(o->f4c, a, b)) {
        func_020077dc(o->f4c, 1);
        o->f7b0 = lvl;
        o->f7b4 = *(vu32 *)0x02fffc3c;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsMode2_020314a8(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_020314a8(UnkObj_020314a8 *o) {
    s32 res;
    BOOL handled;
    BOOL played;
    handled = FALSE;
    res = 0;
    played = FALSE;
    if (func_0203ff08() & 0x18) {
        handled = Try_020314a8(o, 5, 0x1959c577, 0x70c2889a);
        if (handled) {
            if (!(func_0203ff08() & 8)) {
                func_02040414(0x82e627b1);
            } else {
                res = func_020403e4();
            }
            played = TRUE;
        }
        handled = TRUE;
    } else if (func_0203ff08() & 1) {
        if (Try_020314a8(o, 4, 0x1959c577, 0x92bbe319)) {
            func_02040414(func_02042fb8(data_027e018c) == 3 ? 0xc5769b2e : 0x82e627b1);
            played = TRUE;
        }
        handled = TRUE;
    } else if (func_0203ff08() & 4) {
        if (Try_020314a8(o, 3, 0x1959c577, 0x944cfd7c)) {
            func_02040414(func_02042fb8(data_027e018c) == 3 ? 0xc5769b2e : 0x82e627b1);
            played = TRUE;
        }
        handled = TRUE;
    } else if (func_0203fee0(300)) {
        s32 i = func_0203ff14() * 2;
        Try_020314a8(o, 2, data_02106c38[i], data_02106c38[(u32)(i + 1)]);
    } else {
        if (o->f7b0 == 2 && func_020072f8(o->f4c)) {
            func_020077dc(o->f4c, 0);
            o->f7b0 = 0;
            o->f7b4 = 0;
        }
    }
    if (handled) {
        if (IsMode2_020314a8()) {
            func_02041254(0);
            return;
        }
        if (o->f54 != 0) {
            if (o->f54->b5 == 0 || played) {
                o->f54->b10 = res;
                func_02008e88(o->f54);
                o->b78e = 1;
                o->b78d = 0;
                data_027e0188[0x209c] = 1;
                data_027e0060[0x64c] = 1;
            }
            func_02008f88(o->f54);
            if (o->f54->b4) {
                data_021151c4->b10 = 0;
            } else {
                data_021151c4->b10 = 1;
            }
        } else {
            func_020d8504(0);
        }
    }
}
#pragma thumb reset
