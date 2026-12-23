#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern void *gFrontEnd;
extern void *data_027e018c;
u8 *FrontEnd_GetPlayerData(void *, u32, s32);
void *NetManager_GetSession(void *);
BOOL NetSession_IsPlayerActive(void *, u32);

void RaceResults_RemoveInactiveWinPlayers(UnkSlots_0201f754 *p) {
    u8 i;
    if (!p->enabled) {
        return;
    }
    for (i = 0; i < 4; i++) {
        UnkSlot_0201f754 *s = &p->slot[i];
        u32 id = s->id;
        if (id != (u32)-1 && !NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), id) && s->id != (u32)-1) {
            u8 *obj = NULL;
            if (gFrontEnd != NULL) {
                obj = FrontEnd_GetPlayerData(gFrontEnd, s->id, 1);
            }
            s->id = (u32)-1;
            s->val = 0;
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = s->val;
            }
        }
    }
}

#pragma thumb reset
