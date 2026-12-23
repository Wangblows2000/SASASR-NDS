#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 2;
    u8 hi : 6;
} UnkBits2_0206efec;

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits4_0206efec;

u8 *DWCi_AC_GetMemory(s32 mask);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *dst, u8 val, u32 n);

void DWC_AC_SetSpecifyAp(const u8 *name, const void *key, s32 type) {
    u8 *o = DWCi_AC_GetMemory(0x10);
    s32 i;
    u32 n;
    ((UnkBits4_0206efec *)(o + 0xd0c))->lo = 1;
    MI_CpuFill8(o, 0, 0xf0);
    for (i = 0; i < 0x20; i++) {
        if (name[i] == 0) {
            break;
        }
        o[0x40 + i] = name[i];
    }
    if (key == NULL || type == 0) {
        ((UnkBits2_0206efec *)(o + 0xe6))->lo = 0;
        return;
    }
    if (type == 1) {
        n = 5;
    } else if (type == 2) {
        n = 0xd;
    } else {
        n = 0x10;
    }
    MI_CpuCopy8(key, o + 0x80, n);
    ((UnkBits2_0206efec *)(o + 0xe6))->lo = (u8)type;
}

#pragma thumb reset
