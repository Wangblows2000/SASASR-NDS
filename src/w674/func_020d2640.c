#include <nitro/types.h>

#pragma thumb on

extern u32 data_02102858[3];
void func_020d2690(const void *hdr, const u32 *kind, void *seg, u32 *addr);
void func_020d5208(const void *src, void *dst, u32 len);

typedef struct {
    u32 entry9;
    u32 entry7;
    u32 pad8;
    u8 seg[3][0x10];
} UnkStruct_020d2640;

void func_020d2640(UnkStruct_020d2640 *dst, const u8 *hdr) {
    u32 addr = 0x022c0000;
    s32 i;
    dst->entry9 = *(const u32 *)(hdr + 0x24);
    dst->entry7 = *(const u32 *)(hdr + 0x34);
    {
        const u32 *k = data_02102858;
        u8 *seg = dst->seg[0];
        for (i = 0; i < 3; i++) {
            func_020d2690(hdr, k, seg, &addr);
            seg += 0x10;
            k++;
        }
    }
    dst++;
    func_020d5208(hdr + 0x160, dst, 0x88);
}

#pragma thumb reset
