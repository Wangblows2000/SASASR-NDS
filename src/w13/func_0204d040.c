#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
extern UnkG_w13 *data_027e0064;
extern UnkRand_w13 data_02115134;
void func_0204d040(void) {
    u32 buf[20];
    UnkG_w13 *g;
    s32 cnt;
    s32 v;
    BOOL ok;
    s32 i;
    u32 r;
    s32 n;
    g = data_027e0064;
    cnt = 0;
    for (v = 0; v < 20; v++) {
        ok = TRUE;
        for (i = 0; i < g->n; i++) {
            if (v == g->vals[i]) {
                ok = FALSE;
                break;
            }
        }
        if (ok) {
            buf[cnt] = v;
            cnt++;
        }
    }
    r = Rand32_w13(&data_02115134, cnt);
    n = data_027e0064->n;
    data_027e0064->flags[n] = 1;
    data_027e0064->vals[n] = buf[r];
    data_027e0064->n++;
}
#pragma thumb reset
