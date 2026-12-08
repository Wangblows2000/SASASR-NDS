#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_020922dc(void);
s32 func_02091844(u8 **);
s32 func_02091b38(u8 *, s32);

s32 func_02091898(void) {
    u8 *list;
    s32 n;
    if (data_02120454.p == 0 || !func_020922dc()) {
        return 0;
    }
    n = func_02091844(&list);
    return func_02091b38(list, n);
}

#pragma thumb reset
