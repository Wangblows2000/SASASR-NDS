#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_020922dc(void);
u8 *func_020999c4(u32);

u8 func_02091814(void) {
    u8 *r;
    if (data_02120454.p == 0 || !func_020922dc()) {
        return 0xff;
    }
    r = func_020999c4(data_02120454.p->unk64);
    if (r == 0) {
        return 0xff;
    }
    return r[0x16];
}

#pragma thumb reset
