// bss: 0x02124164-0x02124178
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02124164 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
} UnkStruct_02124164;

UnkStruct_02124164 data_02124164 = {0};
u32 func_020c0b54(u32 p0, u32 p1);
void func_020c0b4c(void *mgr);
void func_020c0b80(void *mgr, void *list, u32 addr, u32 size);
void func_020c0ca4(void *mgr, void *list);

void func_020c108c(void) {
    data_02124164.unk4 = func_020c0b54(data_02124164.unkc, data_02124164.unk10 >> 4);
    func_020c0b4c(&data_02124164);
    func_020c0b80(&data_02124164, &data_02124164.unk4, 0, data_02124164.unk8);
    func_020c0ca4(&data_02124164, &data_02124164.unk4);
}

#pragma thumb reset
