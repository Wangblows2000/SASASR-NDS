#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_020922dc(void);
s32 func_02099778(void);

s32 func_020917f4(void) {
    if (data_02120454.p == 0 || !func_020922dc()) {
        return 0;
    }
    return func_02099778();
}

#pragma thumb reset
