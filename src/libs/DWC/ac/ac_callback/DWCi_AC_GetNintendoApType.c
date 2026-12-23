#include <nitro/types.h>
typedef struct {
    u8 pad0[0xd0c];
    u8 mode : 4;
} UnkCtx_0206e2f4;
typedef struct {
    u8 pad0[0xc];
    u8 fc[0x20];
    u16 f2c;
} UnkBss_0206e2f4;
UnkCtx_0206e2f4 *DWCi_AC_GetMemory(u32 id);
s32 DWCi_AC_IsUsbSsid(void *p);
s32 DWCi_AC_IsShopSsid(void *p);
#pragma thumb on
static inline u8 Bit4_0206e2f4(UnkBss_0206e2f4 *b) {
    return (b->f2c >> 4) & 1;
}
s32 DWCi_AC_GetNintendoApType(UnkBss_0206e2f4 *b) {
    UnkCtx_0206e2f4 *c = DWCi_AC_GetMemory(0x10);
    if ((c->mode == 0 || c->mode == 4) && Bit4_0206e2f4(b) == 1 && DWCi_AC_IsUsbSsid(b->fc) == 1) {
        return 6;
    }
    if ((c->mode == 0 || c->mode == 5) && Bit4_0206e2f4(b) == 1 && DWCi_AC_IsShopSsid(b->fc) == 1) {
        return 7;
    }
    return -1;
}
#pragma thumb reset
