#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_02075744(void);
BOOL func_0208fb90(void);
void func_0208fba8(void *, void *, void *, u32, u32, u32, u32, u32);
void func_02091cfc(void);

BOOL func_020912cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2) {
    if (func_02075744() || data_02120454.p->state < 3 || func_0208fb90()) {
        return FALSE;
    }
    data_02120454.p->unk78 = a1;
    data_02120454.p->unk7C = a2;
    func_0208fba8(data_02120454.p->unkD8, data_02120454.p->unk1D8, func_02091cfc, 0, a3, s0, s1, s2);
    return TRUE;
}

#pragma thumb reset
