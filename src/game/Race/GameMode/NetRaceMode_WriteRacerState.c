#include <w7/bits3c.h>
#pragma thumb on
void NetRaceMode_WriteRacerState(void *p0, UnkStruct_Bits3c *p1, u8 *e) {
    p1->b0 = e[0xacc];
    p1->b1 = e[0xacd] == 0;
    p1->c = (u8)*(u32 *)(e + 0xac0);
}
#pragma thumb reset
