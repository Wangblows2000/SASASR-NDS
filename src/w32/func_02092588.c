#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x1c];
    u32 unk1C;
    u8 pad20[8];
    s32 unk28;
} UnkStruct_020996c0;

UnkStruct_020996c0 *func_020996c0(void);
BOOL func_02099718(void);
u32 func_02091898(void);
BOOL func_02099660(void);
s32 func_02091814(void);

s32 func_02092588(void) {
    s32 r = -1;
    u32 m;
    if (func_020996c0() == NULL) {
        return 0;
    }
    if (!func_02099718()) {
        return 0;
    }
    m = func_020996c0()->unk1C;
    m &= func_02091898();
    if (!func_02099660()) {
        m &= ~(1 << func_02091814());
    }
    if ((func_02091898() ^ m) == 0) {
        r = 1;
    } else if ((func_02091898() & m) == 0) {
        r = 0;
    }
    if (r != -1) {
        func_020996c0()->unk28 = (r == 1);
    }
    return func_020996c0()->unk28;
}

#pragma thumb reset
