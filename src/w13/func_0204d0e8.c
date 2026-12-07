#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
extern UnkG_w13 *data_027e0064;
extern UnkRand_w13 data_02115134;
void func_0204d0e8(void) {
    UnkG_w13 *g = data_027e0064;
    s32 i;
    if (g->n == 6) {
        for (i = 0; i < 6; i++) {
            if (g->vals[i] == 0) {
                return;
            }
        }
        i = Rand32_w13(&data_02115134, 5) + 1;
        g->vals[i] = 0;
    }
}
#pragma thumb reset
