#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern void *gFrontEnd;
u8 *FrontEnd_GetPlayerData(void *, u32, s32);

BOOL RaceResults_SetWins(UnkSlots_0201f754 *p, u32 id, u32 val) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->slot[i].id) {
            u8 *obj;
            p->slot[i].val = val;
            obj = NULL;
            if (gFrontEnd != NULL) {
                obj = FrontEnd_GetPlayerData(gFrontEnd, id, 1);
            }
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = p->slot[i].val;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
