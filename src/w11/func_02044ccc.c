#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 *f4;
    u8 pad8[8];
    u32 state;
    u8 pad14[0x3330 - 0x14];
    u32 f3330;
} UnkStruct_02044ccc;

BOOL func_02044088(UnkStruct_02044ccc *o);
u32 func_02091814(void);
void func_02045098(UnkStruct_02044ccc *o, u32 id);
u32 func_02041f9c(u8 *p);
u32 func_02091898(void);
u32 func_02041f94(u8 *p);
u32 func_02092564(void);

void func_02044ccc(UnkStruct_02044ccc *o, s32 ev, s32 a, s32 b, s32 c)
{
    u32 old, cur, diff, i;
    if (ev == 10) {
        func_02044088(o);
        return;
    }
    if (ev == 0) {
        if (a != 0) {
            if (b != 0 || c != 0) {
                o->state = 4;
            }
            return;
        }
        func_02045098(o, func_02091814());
        old = func_02041f9c(o->f4);
        cur = func_02091898();
        diff = cur & (old ^ cur);
        for (i = 0; i < 4; i++) {
            if ((1 << i) & diff) {
                func_02045098(o, i);
            }
        }
        o->state = 7;
        o->f3330 = func_02041f94(o->f4) + 1;
        if (o->f3330 == 4) {
            o->f3330 = 0;
        }
        *(u32 *)(o->f4 + 0xd8) = func_02092564();
    } else {
        func_02044088(o);
    }
}

#pragma thumb reset
