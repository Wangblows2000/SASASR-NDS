#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 b[5];
} UnkMagic_0210ed28;

typedef struct {
    u8 magic[4];
    u32 unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u32 unkC;
    u32 unk10;
    u32 data[1];
} UnkStruct_02094fec;

extern UnkMagic_0210ed28 data_0210ed28;

void func_020d5088(const void *src, void *dst, u32 size);

void func_02094fec(UnkStruct_02094fec *dst, u8 type, const void *src, s32 n) {
    if (src != NULL && n != 0) {
        func_020d5088(src, dst->data, n * 4);
    } else {
        n = 0;
    }
    *(UnkMagic_0210ed28 *)dst->magic = data_0210ed28;
    dst->unk4 = 0x5a;
    dst->unk8 = type;
    dst->unk9 = n * 4;
    dst->unkA = func_020996c0()->unk5D4;
    dst->unkC = func_020996c0()->unk5D8;
    dst->unk10 = func_020996c0()->unk678;
}

#pragma thumb reset
