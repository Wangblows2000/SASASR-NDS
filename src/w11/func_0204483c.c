#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 state;
    u8 pad14[0x31b0 - 0x14];
    u8 f31b0;
    u8 f31b1;
    u8 f31b2;
    u8 f31b3;
    u8 f31b4;
    u8 f31b5;
} UnkStruct_0204483c;

void func_02044104(UnkStruct_0204483c *o);
s32 func_020917f4(void);
void func_020916c4(void);
void func_02090fb0(void);
s32 func_020434ac(UnkStruct_0204483c *o);
void func_0208f034(void);
BOOL func_0206f780(void);
void func_020d6ec8(u32 ms);

void func_0204483c(UnkStruct_0204483c *o)
{
    o->f31b3 = 0;
    func_02044104(o);
    if (o->f31b4 != 0) {
        if (func_020917f4() > 1) {
            func_020916c4();
        }
        func_02090fb0();
        if (func_020434ac(o) == 6) {
            o->state = 4;
        }
        o->f31b4 = 0;
        o->f31b0 = 1;
    }
    if (func_020434ac(o) == 7 || func_020434ac(o) == 6 || func_020434ac(o) == 4 || func_020434ac(o) == 3) {
        o->state = 4;
    }
    if (o->f31b5 != 0) {
        func_0208f034();
        o->f31b5 = 0;
    }
    if (func_020434ac(o) != 9) {
        while (!func_0206f780()) {
            func_020d6ec8(4);
        }
        o->state = 9;
    }
    o->f31b1 = 1;
}

#pragma thumb reset
