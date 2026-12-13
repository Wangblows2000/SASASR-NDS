#include <nitro/types.h>
#include <w188/tp.h>

u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_020d88dc(u32 tag, u32 data, BOOL flag);

#pragma thumb on
void func_020d9e00(void) {
    u32 e = func_020d83fc();
    BOOL ok = FALSE;

    if (func_020d88dc(6, 0x03000000, 0) >= 0) {
        ok = TRUE;
    }
    if (!ok) {
        func_020d8410(e);
        data_0212b6a4.err |= 1;
        if (data_0212b6a4.cb != NULL) {
            data_0212b6a4.cb(0, 4, 0);
        }
        return;
    }
    data_0212b6a4.busy |= 1;
    data_0212b6a4.err &= (u16)~1;
    func_020d8410(e);
}
#pragma thumb reset
