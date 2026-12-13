#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 state;
    u8 pad14[0x31a8 - 0x14];
    u32 f31a8;
    u8 pad31ac[4];
    u8 f31b0;
} UnkStruct_02044a8c;

void func_02044924(void);
void func_0204494c(void);
void func_02044b04(void);
s32 func_020914d0(s32 a, u8 b, void (*c)(void), u32 d, void (*e)(void), u32 f, void (*g)(void), u32 h, u32 i);
BOOL func_02044088(UnkStruct_02044a8c *o);
void func_02044104(UnkStruct_02044a8c *o);

void func_02044a8c(UnkStruct_02044a8c *o, u8 *p)
{
    o->f31a8 = 4;
    o->state = 6;
    if (func_020914d0(2, *p, func_02044b04, 0, func_02044924, 0, func_0204494c, 0, 0) == 0) {
        o->state = 4;
        if (func_02044088(o)) {
            func_02044104(o);
        }
        o->f31b0 = 1;
    } else {
        o->f31b0 = 0;
        if (func_02044088(o)) {
            func_02044104(o);
        }
    }
}

#pragma thumb reset
