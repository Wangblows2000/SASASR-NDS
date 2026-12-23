#include <nitro/types.h>
typedef struct {
    u16 f0;
    u16 level;
    u8 pad4[0xbc];
} UnkBss_0206e5ac;
typedef struct {
    u8 f0;
    u8 id;
    u8 level;
    u8 f3 : 7;
    u8 f3b : 1;
} UnkSlot_0206e5ac;
typedef struct {
    u8 pad0[0x444];
    UnkSlot_0206e5ac slot[11];
    UnkBss_0206e5ac bss[11];
    u8 padcb0[0x5c];
    u8 b0 : 5;
    u8 flag : 1;
} UnkCtx_0206e5ac;
void MIi_CpuCopy32(const void *src, void *dst, u32 n);
#pragma thumb on
static inline u8 Conv_0206e5ac(u16 v) {
    if (v & 2) {
        return v >> 2;
    } else {
        return (v >> 2) + 25;
    }
}
void DWCi_AC_UpdateFoundAp(s32 idx, UnkBss_0206e5ac *b, u8 v, UnkCtx_0206e5ac *c) {
    UnkSlot_0206e5ac *s = &c->slot[idx];
    UnkBss_0206e5ac *d = &c->bss[idx];
    u16 lv = b->level;
    if (c->flag == 1) {
        lv = Conv_0206e5ac(lv);
    }
    if ((u8)lv > s->level) {
        s->level = lv;
        s->f3 = v;
    }
    MIi_CpuCopy32(b, d, 0xc0);
}
#pragma thumb reset
