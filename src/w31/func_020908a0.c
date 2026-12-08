#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

void func_020d5174(void *, u32, u32);
void func_02071c44(void);

void func_020908a0(UnkCtx_02120450 *p, u32 a1, u32 *a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    data_02120450 = p;
    func_020d5174(p, 0, 0x260);
    data_02120450->unk0 = a2;
    data_02120450->state = 0;
    data_02120450->unk8 = a3;
    data_02120450->unkC = s0;
    data_02120450->unk10 = s1;
    data_02120450->cb = (void (*)(s32, s32, u32))s2;
    data_02120450->unk18 = s3;
    data_02120450->unk1C = a1;
    func_02071c44();
}

#pragma thumb reset
