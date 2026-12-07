// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

extern u32 data_021145cc;
BOOL func_02005f1c(u32 ctx, UnkStruct_Handle4 a, UnkStruct_Handle4 b);
u32 func_020030d0(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);

u32 func_020031ac(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d) {
    if (func_02005f1c(data_021145cc, a, b)) {
        return func_020030d0(a, b, c, d);
    }
    return 0;
}

#pragma thumb reset
