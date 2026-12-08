#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
BOOL func_020d3f14(u32 a, u32 b, u32 c);

BOOL func_020d3f58(u16 a, u16 b) {
    s32 e = func_020d83fc();
    if (data_021295f0.work[0x50d] != 0) {
        func_020d8410(e);
        return FALSE;
    }
    if (!func_020d3f14(a, 8, b)) {
        func_020d8410(e);
        return FALSE;
    }
    *(u16 *)(data_021295f0.work + 0x10) = b;
    *(u16 *)(data_021295f0.work + 0x500) = a;
    *(u16 *)(data_021295f0.work + 0x502) = 8;
    func_020d8410(e);
    return TRUE;
}

#pragma thumb reset
