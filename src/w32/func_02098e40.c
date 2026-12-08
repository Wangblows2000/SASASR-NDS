#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 func_02099778(void);
W32Peer *func_020999a4(s32 i);
u32 func_02091898(void);
s32 func_02094eb8(s32 type, u32 a, u32 b, u16 c, void *d, s32 e);
BOOL func_02096258(void);
void func_02097d2c(void);

BOOL func_02098e40(void) {
    s32 n;
    s32 i;
    W32Peer *p;
    u32 tmp;
    func_020996c0();
    n = func_02099778();
    for (i = 1; i < n; i++) {
        p = func_020999a4(i);
        tmp = func_02091898();
        func_02094eb8((func_020996c0()->unk788 & (1 << p->unk16)) ? 0x55 : 0x52, p->unk0, p->unk4, p->unkC, &tmp, 1);
        if (func_02096258()) {
            return FALSE;
        }
    }
    func_02097d2c();
    return TRUE;
}

#pragma thumb reset
