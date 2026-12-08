#include <nitro/types.h>

typedef struct {
    s32 f0;
    u16 f4;
    u8 pad6[0x20c - 6];
    u8 f20c;
    u8 f20d;
    u8 f20e;
} Obj_0200626c;

s32 func_020c9ec8(void);
void func_020c95f8(u16);
void func_020c9e58(s32, void *, s32, void (*)(void), Obj_0200626c *, s32, s32, s32, s32);
void func_02006358(void);

#pragma thumb on

static inline BOOL IsState_0200626c(u8 s)
{
    return (BOOL)((u8)func_020c9ec8() == s ? TRUE : FALSE);
}

u8 func_0200626c(Obj_0200626c *o, void *a, s32 b, s32 c)
{
    if (o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    o->f20e = 0;
    if (IsState_0200626c(1)) {
        o->f20d = 1;
        func_020c95f8(o->f4);
        func_020c9e58(b, a, c, func_02006358, o, 1, 6, 1, 0);
    }
    if (IsState_0200626c(2)) {
        o->f20d = 1;
        func_020c95f8(o->f4);
        func_020c9e58(b, a, c, func_02006358, o, 1, 6, 1, 0);
    }
    if (IsState_0200626c(3)) {
        o->f20d = 1;
        func_020c95f8(o->f4);
        func_020c9e58(b, a, c, func_02006358, o, 1, 6, 1, 0);
    }
    return o->f20d;
}

#pragma thumb reset
