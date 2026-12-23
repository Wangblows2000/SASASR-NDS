#include <nitro/types.h>
#include <w60/blk10.h>

#pragma thumb on

u64 OS_GetTick(void);
u64 _ll_udiv(u64 a, u64 b);
u32 WCM_GetAllowedChannel(void);
void WCM_SearchAsync(void *a, void *b, u32 c);
s32 DWCi_AC_GoToNextSearch(W60Blk10 *o, s32 st);

s32 DWCi_AC_ProcessDirectedSearch(W60Blk10 *o) {
    u64 ms = _ll_udiv((OS_GetTick() - o->tick) << 6, 0x82ea);

    if (ms >= o->timeout || o->flags[o->idx].flag == 1) {
        o->flags[o->idx].flag = 1;
        for (; o->idx < o->n; o->idx++) {
            if (!o->flags[o->idx].flag) {
                break;
            }
        }
        if (o->n <= o->idx) {
            o->idx = 0;
            return DWCi_AC_GoToNextSearch(o, 4);
        } else {
            BOOL ok = TRUE;
            u16 bit = 1 << (o->ent[o->idx].f36 - 1);
            if (!(WCM_GetAllowedChannel() & bit)) {
                ok = FALSE;
            }
            if (ok == TRUE) {
                o->tick = OS_GetTick();
                WCM_SearchAsync(o->ent[o->idx].f4, o->ent[o->idx].fc, (u16)(0x300000 | (o->ent[o->idx].f36 - 1)));
            } else {
                o->flags[o->idx].flag = 1;
            }
        }
    }
    return 4;
}

#pragma thumb reset
