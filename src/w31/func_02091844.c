#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_020922dc(void);
s32 func_02099778(void);
u8 *func_020999a4(s32);
void func_020d5174(void *, u32, u32);
extern u8 data_0212045c[];

s32 func_02091844(u8 **out) {
    s32 i;
    if (data_02120454.p == 0 || !func_020922dc()) {
        return 0;
    }
    func_020d5174(data_0212045c, 0, 0x20);
    for (i = 0; i < func_02099778(); i++) {
        data_0212045c[i] = func_020999a4(i)[0x16];
    }
    *out = data_0212045c;
    return func_02099778();
}

#pragma thumb reset
