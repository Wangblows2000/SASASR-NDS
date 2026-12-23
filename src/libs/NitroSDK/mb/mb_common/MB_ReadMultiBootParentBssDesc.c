#include <nitro/types.h>

#pragma thumb on

void MI_CpuCopy8(const void *src, void *dst, u32 size);

void MB_ReadMultiBootParentBssDesc(u8 *p, u16 a, u16 b, BOOL c, BOOL d) {
    MI_CpuCopy8(*(u16 *)0x02fffc40 == 2 ? (void *)0x02fffc42 : NULL, p, 0x3c);
    *(u16 *)(p + 0x3c) = 0x10;
    *(u16 *)(p + 0x40) = 1;
    *(u8 *)(p + 0x42) = 0;
    *(u32 *)(p + 0x44) = *(u16 *)(p + 0xc) | (*(u16 *)(p + 0xe) << 16);
    *(u16 *)(p + 0x48) = *(u16 *)(p + 0x10);
    *(u8 *)(p + 0x4a) = 0;
    *(u16 *)(p + 0x4c) = a;
    *(u16 *)(p + 0x4e) = b;
    *(u8 *)(p + 0x4b) = (c ? 4 : 0) | (d ? 8 : 0) | 1;
}

#pragma thumb reset
