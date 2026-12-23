#include <nitro/types.h>
typedef struct {
    u16 f0;
    u16 level;
    u8 pad4[0xbc];
} UnkBss_0206e554;
typedef struct {
    u8 f0;
    u8 id;
    u8 level;
    u8 f3 : 7;
    u8 f3b : 1;
} UnkSlot_0206e554;
typedef struct {
    u8 pad0[0x444];
    UnkSlot_0206e554 slot[11];
    UnkBss_0206e554 bss[11];
    u8 padcb0[0x5c];
    u8 b0 : 5;
    u8 flag : 1;
} UnkCtx_0206e554;
void WCMi_CopyBssDesc(UnkBss_0206e554 *src, UnkBss_0206e554 *dst);
#pragma thumb on
static inline u8 Conv_0206e554(u16 v) {
    if (v & 2) {
        return v >> 2;
    } else {
        return (v >> 2) + 25;
    }
}
void DWCi_AC_AddFoundAp(u8 id, UnkBss_0206e554 *b, u8 v, UnkCtx_0206e554 *c) {
    UnkSlot_0206e554 *s = &c->slot[10];
    UnkBss_0206e554 *d = &c->bss[10];
    u16 lv;
    s->id = id;
    lv = b->level;
    if (c->flag == 1) {
        lv = Conv_0206e554(lv);
    }
    s->level = lv;
    s->f3 = v;
    WCMi_CopyBssDesc(b, d);
}
#pragma thumb reset
