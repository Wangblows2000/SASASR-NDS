#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

extern u8 data_0210e8c8[];
extern u8 data_0210e8f8[];
s32 func_020df5f4(void *ctx, const void *send, void *recv);

BOOL func_0208b75c(const void *send) {
    s32 r = func_020df5f4((u8 *)data_02120380.f4 + 0x13e0, send, (u8 *)data_02120380.f4 + 0x1c00);
    if (r == 7) {
        if (data_02120380.log) {
            data_02120380.log(0x08000000, data_0210e8c8);
        }
        return FALSE;
    }
    if (r == 5) {
        if (data_02120380.log) {
            data_02120380.log(0x08000000, data_0210e8f8);
        }
        func_0208ad94(r);
        return FALSE;
    }
    if (r != 0) {
        func_0208ad94(r);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
