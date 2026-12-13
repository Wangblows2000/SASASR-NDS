#include <nitro/types.h>

typedef struct {
    u16 init;
    u16 pad2;
    u32 busy;
    u32 x8;
    u32 xc;
    u32 x10;
    u32 x14;
    u32 x18;
    u32 x1c;
    u32 x20;
} UnkStruct_02129b20;

extern UnkStruct_02129b20 data_02129b20;
u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
BOOL func_020d8ec0(void);

#pragma thumb on
s32 func_020d8a38(u32 a, u32 b, u32 c) {
    u32 e = func_020d83fc();
    if (data_02129b20.busy) {
        func_020d8410(e);
        return 1;
    }
    data_02129b20.busy = 1;
    func_020d8410(e);
    data_02129b20.x18 = 0;
    data_02129b20.x1c = 0;
    data_02129b20.xc = a;
    data_02129b20.x8 = b;
    data_02129b20.x14 = c;
    if (func_020d8ec0()) {
        return 0;
    }
    data_02129b20.busy = 0;
    return 3;
}
#pragma thumb reset
