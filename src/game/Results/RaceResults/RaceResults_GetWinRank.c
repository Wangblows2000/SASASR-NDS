#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

s32 RaceResults_GetWinRank(UnkSlots_0201f754 *p, u32 id) {
    u32 val; u8 i; s32 count;
    count = 0;
    val = (u32)-1;
    for (i = 0; i < 4; i++) {
        if (id == p->slot[i].id) {
            val = p->slot[i].val;
            count++;
        } else if (p->slot[i].id != (u32)-1) {
            count++;
        }
    }
    if (val == (u32)-1) {
        return count;
    }
    for (i = 0; i < 4; i++) {
        if (p->slot[i].id != (u32)-1 && p->slot[i].val <= val) {
            count--;
        }
    }
    return count;
}

#pragma thumb reset
