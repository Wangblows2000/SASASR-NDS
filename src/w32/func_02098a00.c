#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

typedef struct {
    u8 magic[4];
    u32 unk4;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u32 unkC;
    u32 unk10;
} UnkHdr_02098a00;

s32 func_020918f8(void);
void func_020d5208(const void *src, void *dst, u32 size);
void func_02095110(u8 type, u32 b, u32 c, u16 d, void *buf, s32 n);

void func_02098a00(const u8 *buf, s32 len) {
    UnkHdr_02098a00 h;
    u32 data[0x20];
    if (func_020918f8() == 4 ||
        (func_020918f8() == 5 && (func_020996c0()->unk14 == 2 || func_020996c0()->unk14 == 3))) {
        func_020d5208(buf, &h, 0x14);
        h.unk10 = *(volatile u32 *)&h.unk10;
        if (h.unk4 == 0x5a && len == h.unk9 + 0x14) {
            func_020d5208(buf + 0x14, data, h.unk9);
            func_02095110(h.unk8, h.unk10, h.unkC, h.unkA, data, h.unk9 >> 2);
        }
    }
}

#pragma thumb reset
