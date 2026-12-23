#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    u8 mac[6];
    u16 len;
    u8 ssid[0x20];
    u8 pad2c[0x94];
} UnkBss_0206e43c;

typedef struct {
    u8 f0;
    u8 id;
    u8 level;
    u8 f3;
} UnkSlot_0206e43c;

typedef struct {
    u8 pad0[0x444];
    UnkSlot_0206e43c slot[11];
    UnkBss_0206e43c bss[11];
    u8 padcb0[0x62];
    u8 count;
} UnkCtx_0206e43c;

s32 strncmp(const void *a, const void *b, u32 n);
void DWCi_AC_AddFoundAp(u8 id, UnkBss_0206e43c *b, u8 v, UnkCtx_0206e43c *c);
void DWCi_AC_UpdateFoundAp(s32 idx, UnkBss_0206e43c *b, u8 v, UnkCtx_0206e43c *c);

#pragma thumb on

/* byte offset into bss[]; keep the MAC base and the entry offset separate */
#define ENT_MAC(c, off) ((u8 *)(c)->bss[0].mac + (off))
#define ENT_SSID(c, off) ((c)->bss[0].ssid + (off))

/* Locals of an inlined function get ascending stack slots in declaration order. */
static inline s32 FindBss_0206e43c(UnkBss_0206e43c *b, UnkCtx_0206e43c *c) {
    s32 n;
    s32 off;
    u8 m0;
    s32 r;
    s32 i;

    r = -1;
    i = 0;
    n = c->count;
    if (i < n) {
        m0 = b->mac[0];
        do {
            BOOL e1;
            BOOL e2;
            BOOL e3;
            BOOL e4;
            BOOL e5;

            e5 = FALSE;
            e4 = FALSE;
            e3 = FALSE;
            e2 = FALSE;
            e1 = FALSE;
            off = i * sizeof(UnkBss_0206e43c);
            if (m0 == ENT_MAC(c, off)[0] && b->mac[1] == ENT_MAC(c, off)[1]) {
                e1 = TRUE;
            }
            if (e1 && b->mac[2] == ENT_MAC(c, off)[2]) {
                e2 = TRUE;
            }
            if (e2 && b->mac[3] == ENT_MAC(c, off)[3]) {
                e3 = TRUE;
            }
            if (e3 && b->mac[4] == ENT_MAC(c, off)[4]) {
                e4 = TRUE;
            }
            if (e4 && b->mac[5] == ENT_MAC(c, off)[5]) {
                e5 = TRUE;
            }
            if (e5 && strncmp(b->ssid, ENT_SSID(c, off), b->len) == 0) {
                r = i;
                break;
            }
        } while (++i < n);
    }
    return r;
}

s32 DWCi_AC_RegisterFoundAp(int id, UnkBss_0206e43c *b, u8 v, UnkCtx_0206e43c *c) {
    s32 r = FindBss_0206e43c(b, c);

    if (r == -1) {
        DWCi_AC_AddFoundAp(id, b, v, c);
        if (c->count < 10) {
            c->count++;
        }
        r = 10;
    } else {
        DWCi_AC_UpdateFoundAp(r, b, v, c);
    }
    return r;
}

#pragma thumb reset
