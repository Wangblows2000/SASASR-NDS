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
} UnkStruct_020409f0;

s32 func_02040d84(UnkStruct_020409f0 *, u32);
u32 func_020d83fc(void);
void func_020d8410(u32);
void func_020d4270(u32);

void func_020409f0(UnkStruct_020409f0 *p) {
    u16 ch;
    p->f0 = 3;
    for (ch = 1; ch < 16; ch++) {
        u32 bit = 1 << ch;
        if ((p->f2 & bit) && func_02040d84(p, ch) == 1) {
            u16 m = ~bit;
            u32 e = func_020d83fc();
            p->f2 &= m;
            p->f4 &= m;
            p->f6 &= m;
            p->f8 &= m;
            p->fa &= m;
            p->fc &= m;
            func_020d8410(e);
            func_020d4270(ch);
        }
    }
}

#pragma thumb reset
