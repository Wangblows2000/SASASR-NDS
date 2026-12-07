#include <nitro/types.h>

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
    s32 f80;
} UnkStruct_02058ac0;

void func_02059700(UnkStruct_02058ac0 *o);

#pragma thumb on
s32 func_02058ac0(UnkStruct_02058ac0 *o) {
    func_02059700(o);
    switch (o->f7c) {
    case 2:
        return 3;
    case 6:
        return 4;
    case 1:
        return 0x1c;
    }
    o->f7c = 6;
    o->f80 = 4;
    return 0;
}
#pragma thumb reset
