#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 2;
    u8 hi : 6;
} UnkBits_0206ec38;

void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCi_AC_MakeUsbWepKey(void *a, void *b);
void DWCi_AC_MakeShopWepKey(void *a, void *b);

BOOL DWCi_AC_MakeWepKey(u8 *o, s32 kind, u8 *out) {
    switch (kind) {
    case 2:
        o += 0x100;
    case 1:
        o += 0x100;
    case 0:
        out[0] = ((UnkBits_0206ec38 *)(o + 0xe6))->lo;
        MI_CpuCopy8(o + 0x80, out + 2, 0x10);
        break;
    case 5:
        o += 0x100;
    case 4:
        o += 0x100;
    case 3:
        out[0] = 1;
        MI_CpuCopy8(o + 0xd1, out + 2, 5);
        break;
    case 6:
        out[0] = 2;
        DWCi_AC_MakeUsbWepKey(o + 0x47c + o[0xd13] * 0xc0, out + 2);
        break;
    case 7:
        out[0] = 2;
        DWCi_AC_MakeShopWepKey(o + 0x47c + o[0xd13] * 0xc0, out + 2);
        break;
    case 8:
    case 9:
        break;
    }
    if (out[0] != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
