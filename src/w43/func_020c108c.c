// bss: 0x02124164-0x02124168
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02124164 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
} UnkStruct_02124164;

u32 data_02124164 = 0;
extern u32 data_02124168;
u32 func_020c0b54(u32 p0, u32 p1);
void func_020c0b4c(void *mgr);
void func_020c0b80(void *mgr, void *list, u32 addr, u32 size);
void func_020c0ca4(void *mgr, void *list);

#define MGR ((UnkStruct_02124164 *)&data_02124164)

void func_020c108c(void) {
    MGR->unk4 = func_020c0b54(MGR->unkc, MGR->unk10 >> 4);
    func_020c0b4c(&data_02124164);
    func_020c0b80(&data_02124164, &data_02124168, 0, MGR->unk8);
    func_020c0ca4(&data_02124164, &data_02124168);
}

#pragma thumb reset
