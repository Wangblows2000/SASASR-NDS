#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern void *gFrontEnd;
u8 *FrontEnd_GetPlayerData(void *, u32, s32);

BOOL RaceResults_RemoveWinPlayer(UnkSlots_0201f754 *p, u32 id) {
    u8 i;
    if (!p->enabled) {
        return FALSE;
    }
    for (i = 0; i < 4; i++) {
        if (id == p->slot[i].id) {
            if (p->slot[i].id != (u32)-1) {
                u8 *obj = NULL;
                if (gFrontEnd != NULL) {
                    obj = FrontEnd_GetPlayerData(gFrontEnd, p->slot[i].id, 1);
                }
                p->slot[i].id = (u32)-1;
                p->slot[i].val = 0;
                if (obj != NULL) {
                    *(u32 *)(obj + 0x14) = p->slot[i].val;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
