#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern UnkSlots_0201f754 *gRaceResults;

u32 ResultList_GetWins(u8 *p, s32 idx) {
    u32 id = *(u32 *)(p + idx * 32 + 0x20);
    u8 i;
    UnkSlots_0201f754 *s = gRaceResults;
    for (i = 0; i < 4; i++) {
        if (id == s->slot[i].id) {
            return s->slot[i].val;
        }
    }
    return 0;
}

#pragma thumb reset
