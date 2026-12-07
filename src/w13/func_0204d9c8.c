#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u8 pad[0x14]; u8 f14[8]; } UnkMsg_0204d9c8;
extern UnkG_w13 *data_027e0064;
void func_0206c650(void *, u32);
void func_0204d9c8(void *o, UnkMsg_0204d9c8 *m) {
    UnkG_w13 *g = data_027e0064;
    u32 *fl = g->flags;
    u32 i;
    for (i = 0; i < 8; i++) {
        if (fl[i] == 0) {
            func_0206c650(m->f14, g->vals[i]);
            return;
        }
    }
}
#pragma thumb reset
