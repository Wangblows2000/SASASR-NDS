#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL func_02075744(void);
void func_02091a70(void);
void func_02091b08(s32);
void func_020922a0(u32);
void func_02092b6c(u32, u8, void *, u32, u32, u32, u32, u32, u32);
void func_02091d10(void);

BOOL func_020914d0(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    if (func_02075744() || data_02120454.p->state != 3) {
        return FALSE;
    }
    func_02091a70();
    data_02120454.p->unk80 = a2;
    data_02120454.p->unk84 = a3;
    func_02091b08(4);
    func_020922a0(2);
    func_02092b6c(a0, a1 - 1, func_02091d10, 0, s0, s1, s2, s3, s4);
    return TRUE;
}

#pragma thumb reset
