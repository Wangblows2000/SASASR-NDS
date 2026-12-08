#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL func_020972d4(u32 a);
s32 func_02099778(void);
BOOL func_02099adc(void);
u64 func_020d7dd8(void);
void func_020996cc(s32 a);
BOOL func_02096844(void *p);

BOOL func_0209777c(void) {
    if (!func_020972d4(func_020996c0()->unk650)) {
        return FALSE;
    }
    if (func_02099778() > 1 || func_02099adc()) {
        u64 t = func_020d7dd8();
        func_020996c0()->unk658 = t;
        func_020996cc(0x17);
    } else if (!func_02096844(func_020996c0()->unk680)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
