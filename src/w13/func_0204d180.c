#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; } UnkArgs_0204d180;
typedef struct { u8 pad[0xc]; UnkArgs_0204d180 *fc; } UnkMsg_0204d180;
extern UnkG_w13 *data_027e0064;
void func_0204d180(void *o, UnkMsg_0204d180 *m) {
    UnkArgs_0204d180 *a;
    u8 b;
    u32 c;
    s32 n;
    a = m->fc;
    b = a->f4;
    c = a->f8;
    n = data_027e0064->n;
    data_027e0064->flags[n] = a->f0;
    data_027e0064->extra[n] = b;
    data_027e0064->vals[n] = c;
    data_027e0064->n++;
}
#pragma thumb reset
