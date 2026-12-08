#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
    u64 tick;
} UnkStruct_02120414;
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64, u64);
extern UnkStruct_02120414 data_02120414;

BOOL func_0208f3e8(u32 ms) {
    BOOL r;
    u64 e;
    if (ms == 0xffffffff) {
        data_02120414.tick = func_020d7dd8();
        return TRUE;
    }
    e = func_020e7ef4((func_020d7dd8() - data_02120414.tick) << 6, 0x82ea);
    r = FALSE;
    if (ms < e) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset
