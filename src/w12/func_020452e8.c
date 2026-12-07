#include <w12/wl.h>

#pragma thumb on

extern u8 data_02108224[];
u32 func_0208efd8(void *, u32);
void func_02040444(u32, u32);

typedef struct {
    UnkStruct_wl b;
    u8 pad[0x31b5 - sizeof(UnkStruct_wl)];
    u8 unk31b5;
    u8 pad31b6[2];
    u32 unk31b8;
    u8 pad31bc[0x3270 - 0x31bc];
    u32 unk3270;
} UnkStruct_020452e8;

void func_020452e8(UnkStruct_020452e8 *o) {
    u32 r = func_0208efd8(data_02108224, o->unk3270);
    u8 one = 1;
    BOOL flag = TRUE;
    switch (r) {
    case 0:
        flag = FALSE;
        o->unk31b5 = one;
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        o->unk31b5 = one;
        break;
    case 4:
        o->b.state = 4;
        func_02040444(o->b.unkc, 5);
        break;
    case 5:
        o->b.state = 4;
        func_02040444(o->b.unkc, 5);
        break;
    case 6:
        o->b.state = 4;
        func_02040444(o->b.unkc, 5);
        break;
    }
    if (flag) {
        if (func_02044088(&o->b)) {
            func_02044104(&o->b);
        }
    }
    if (!flag && o->unk31b8 == 0) {
        func_02040444(o->b.unkc, 2);
    }
}

#pragma thumb reset
