#include <nitro/types.h>
typedef struct {
    u8 pad[0xc0];
} UnkBss_0206e614;
typedef struct {
    u8 f0;
    u8 id;
    u8 level;
    u8 f3 : 7;
    u8 f3b : 1;
} UnkSlot_0206e614;
typedef struct {
    u8 pad0[0x444];
    UnkSlot_0206e614 slot[11];
    UnkBss_0206e614 bss[11];
    u8 padcb0[0x5c];
    u8 b0 : 7;
    u8 flag : 1;
} UnkCtx_0206e614;
s32 func_0206e368(UnkBss_0206e614 *b);
void func_020d5088(const void *src, void *dst, u32 n);
void func_020d5074(u32 v, void *dst, u32 n);
#pragma thumb on
void func_0206e614(int idx, UnkCtx_0206e614 *c) {
    UnkBss_0206e614 tb;
    UnkSlot_0206e614 ts;
    UnkSlot_0206e614 *slot = c->slot;
    UnkBss_0206e614 *bss = c->bss;
    int j;
    for (j = idx - 1; j >= 0; j--) {
        BOOL swap = FALSE;
        if (c->flag == 1 && func_0206e368(&bss[idx]) == 1) {
            if (slot[idx].level < slot[j].level) {
                if (func_0206e368(&bss[j]) == 0)
                    swap = TRUE;
            } else {
                swap = TRUE;
            }
        } else if (slot[idx].id >= 7 && slot[idx].id <= 10) {
            if (slot[idx].level >= slot[j].level) {
                if ((slot[j].id >= 7 && slot[j].id <= 10) || slot[j].f0 + slot[j].id + slot[j].level + slot[j].f3 + slot[j].f3b == 0)
                    swap = TRUE;
            }
        } else {
            if (slot[idx].level >= slot[j].level) {
                if (c->flag == 1) {
                    if (func_0206e368(&bss[j]) == 0)
                        swap = TRUE;
                } else {
                    swap = TRUE;
                }
            } else if (slot[j].id >= 7 && slot[j].id <= 10) {
                swap = TRUE;
            }
        }
        if (swap == TRUE) {
            func_020d5088(&slot[j], &ts, 4);
            func_020d5088(&slot[idx], &slot[j], 4);
            func_020d5088(&ts, &slot[idx], 4);
            func_020d5088(&bss[j], &tb, 0xc0);
            func_020d5088(&bss[idx], &bss[j], 0xc0);
            func_020d5088(&tb, &bss[idx], 0xc0);
            idx = j;
        }
    }
    func_020d5074(0, &slot[10], 4);
    func_020d5074(0, &bss[10], 0xc0);
}
#pragma thumb reset
