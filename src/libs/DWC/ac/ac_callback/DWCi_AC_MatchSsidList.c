#include <nitro/types.h>
typedef struct {
    u8 pad0[0xa];
    u16 len;
    u8 ssid[0x20];
} UnkBss_0206e36c;
typedef struct {
    u8 f0;
    u8 id;
    u8 f2;
    u8 len;
    u8 ssid[0x20];
} UnkEnt_0206e36c;
s32 DWCi_AC_GetNintendoApType(UnkBss_0206e36c *b);
s32 strncmp(const void *a, const void *b, u32 n);
#pragma thumb on
#pragma opt_dead_assignments off
static inline u32 Len_0206e36c(UnkEnt_0206e36c *t) { return t->len; }
s32 DWCi_AC_MatchSsidList(UnkBss_0206e36c *b, s32 n, UnkEnt_0206e36c *tab) {
    s32 r;
    s32 i;
    volatile u32 l8;
    volatile u32 len;
    const u8 *ss;
    if (b->len == 0x20) {
        r = DWCi_AC_GetNintendoApType(b);
        if (r > 0) {
            return r;
        }
    }
    i = 0;
    if (i < n) {
        len = b->len;
        ss = b->ssid;
        l8 = (u8)len;
        do {
            if (l8 == Len_0206e36c(tab) && strncmp(ss, tab->ssid, len) == 0) {
                return tab->id;
            }
            i++;
            tab++;
        } while (i < n);
    }
    return -1;
}
#pragma thumb reset
