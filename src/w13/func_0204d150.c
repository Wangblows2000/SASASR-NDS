#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 f0; } UnkArgs_0204d150;
typedef struct { u8 pad[0xc]; UnkArgs_0204d150 *fc; } UnkMsg_0204d150;
extern UnkG_w13 *data_027e0064;
void func_0204d150(void *o, UnkMsg_0204d150 *m) {
    u8 v = m->fc->f0;
    data_027e0064->n = 1;
    data_027e0064->flags[0] = 0;
    data_027e0064->vals[0] = v;
}
#pragma thumb reset
