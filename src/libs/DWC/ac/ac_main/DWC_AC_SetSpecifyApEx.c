#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_AC_GetMemory(s32 mask);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MI_CpuFill8(void *dst, u8 val, u32 n);
void DWC_AC_SetSpecifyAp(const u8 *name, void *b, s32 c);

void DWC_AC_SetSpecifyApEx(const u8 *name, void *b, s32 c, s32 unused, const void *key, s32 mode) {
    u8 *p = DWCi_AC_GetMemory(1);
    DWCi_AC_GetMemory(0x10);
    if (key != NULL) {
        MI_CpuCopy8(key, p + 0x18, 10);
    } else {
        MI_CpuFill8(p + 0x18, 0, 10);
    }
    p[0x22] = mode;
    DWC_AC_SetSpecifyAp(name, b, c);
}

#pragma thumb reset
