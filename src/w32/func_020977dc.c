#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 func_02099718(void);
s32 func_02099778(void);
BOOL func_02099adc(void);
W32Peer *func_020999a4(s32 i);
void func_02097410(u8 id, s32 b);
void func_020996cc(s32 a);

void func_020977dc(void) {
    s32 i;
    if (func_02099718() == 2) {
        for (i = 1; i < func_02099778(); i++) {
            func_02097410(func_020999a4(i)->unk16, 4);
        }
        if (func_02099adc()) {
            func_02097410(func_020996c0()->unk56A, 4);
        }
        func_020996cc(0x14);
    }
}

#pragma thumb reset
