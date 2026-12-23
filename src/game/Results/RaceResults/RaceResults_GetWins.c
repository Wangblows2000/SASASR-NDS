#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

u32 RaceResults_GetWins(UnkSlots_0201f754 *p, u32 id) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->slot[i].id) {
            return p->slot[i].val;
        }
    }
    return 0;
}

#pragma thumb reset
