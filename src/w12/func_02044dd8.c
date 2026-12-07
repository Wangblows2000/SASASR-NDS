#include <nitro/types.h>

#pragma thumb on

u32 func_02041f9c(u32);
u32 func_02041f94(u32);
BOOL func_0209a32c(u8);
BOOL func_02044088(void *);
void func_02044104(void *);

typedef struct {
    u8 pad0[4];
    u32 h;
    u8 pad8[0x3338 - 8];
    u32 idx;
    u32 timer;
} UnkStruct_02044dd8;

void func_02044dd8(UnkStruct_02044dd8 *o) {
    u32 mask;
    u32 i;
    u32 cur;
    if (++o->timer >= 0x5a) {
        o->timer = 0;
        i = 0;
        mask = func_02041f9c(o->h);
        mask &= ~(1 << func_02041f94(o->h));
        if (mask != 0) {
            do {
                if (++o->idx >= 4) {
                    o->idx = 0;
                }
                cur = o->idx;
                if ((1 << cur) & mask) {
                    break;
                }
                i++;
            } while (i < 4);
            if (!func_0209a32c(cur)) {
                if (func_02044088(o)) {
                    func_02044104(o);
                }
            }
        }
    }
}

#pragma thumb reset
