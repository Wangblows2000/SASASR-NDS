#include <nitro/types.h>
typedef struct {
    u8 pad0[0xa];
    u16 len;
    u8 ssid[0x20];
    u8 pad2c[0x94];
} UnkBss_0206e3c4;
typedef struct {
    u8 f0;
    u8 id;
    u8 f2;
    u8 f3;
} UnkSlot_0206e3c4;
typedef struct {
    u8 pad0[0x444];
    UnkSlot_0206e3c4 slot[11];
    UnkBss_0206e3c4 bss[11];
    u8 padcb0[0x62];
    u8 count;
} UnkCtx_0206e3c4;
s32 DWCi_AC_GetNintendoApType(UnkBss_0206e3c4 *b);
s32 strncmp(const void *a, const void *b, u32 n);
#pragma thumb on
s32 DWCi_AC_MatchFoundAp(UnkBss_0206e3c4 *b, UnkCtx_0206e3c4 *c) {
    s32 i;
    s32 r;
    s32 n;
    u16 len;
    if (b->len == 0x20) {
        r = DWCi_AC_GetNintendoApType(b);
        if (r > 0) {
            return r;
        }
    }
    n = c->count;
    i = 0;
    if (i < n) {
    len = b->len;
    do {
        if (len == c->bss[i].len && strncmp(b->ssid, c->bss[i].ssid, len) == 0) {
            return c->slot[i].id;
        }
        i++;
    } while (i < n);
    }
    return -1;
}
#pragma thumb reset
