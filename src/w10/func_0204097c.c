#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_0204097c;

BOOL func_020d1334(u32, int);
u32 func_020d83fc(void);
void func_020d8410(u32);
void func_020d4270(u32);

void func_0204097c(UnkStruct_0204097c *p, u32 ch) {
    u32 e;
    if (func_020d1334(ch, 0) == 0) {
        u16 m = ~(1 << ch);
        e = func_020d83fc();
        p->f2 &= m;
        p->f4 &= m;
        p->f6 &= m;
        p->f8 &= m;
        p->fa &= m;
        p->fc &= m;
        func_020d8410(e);
        func_020d4270(ch);
    } else {
        e = func_020d83fc();
        p->f4 &= (u16)~(1 << ch);
        p->f2 &= (u16)~(1 << ch);
        func_020d8410(e);
    }
}

#pragma thumb reset
