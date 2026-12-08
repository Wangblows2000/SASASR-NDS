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
} UnkHdr_02098a70;

extern u8 data_0210ed28[];

s32 func_020918f8(void);
void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020e392c(const void *a, const void *b, u32 n);
BOOL func_02095110(u8 type, u32 b, u32 c, u16 d, void *buf, s32 n);

void func_02098a70(const u8 *buf, s32 len) {
    s32 off = 0;
    const u8 *p;
    UnkHdr_02098a70 h;
    u32 data[0x20];
    if (func_020918f8() == 4 ||
        (func_020918f8() == 5 && (func_020996c0()->unk14 == 2 || func_020996c0()->unk14 == 3))) {
        if (len >= 0x14) {
            p = buf;
            p += 0x14;
            do {
                func_020d5208(buf, &h, 0x14);
                h.unk10 = *(volatile u32 *)&h.unk10;
                if (func_020e392c(&h, data_0210ed28, 4) != 0) {
                    break;
                }
                if (h.unk4 != 0x5a) {
                    break;
                }
                func_020d5208(p, data, h.unk9);
                if (!func_02095110(h.unk8, h.unk10, h.unkC, h.unkA, data, h.unk9 >> 2)) {
                    break;
                }
                off += h.unk9 + 0x14;
            } while (off + 0x14 <= len);
        }
    }
}

#pragma thumb reset
