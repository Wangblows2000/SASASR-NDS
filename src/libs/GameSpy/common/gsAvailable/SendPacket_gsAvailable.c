/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120ee8[];
extern u8 sAC_gsAvailable[];
extern u8 data_02120ef0[];
s32 sendto();
s32 current_time();

void SendPacket_gsAvailable(void) {
    sendto(*(u32 *)sAC_gsAvailable, data_02120ef0, *(u32 *)((u8 *)sAC_gsAvailable + 0x4c), 0, data_02120ee8, 8);
    s32 t0 = current_time();
    *(u32 *)((u8 *)sAC_gsAvailable + 0x50) = t0;
}

#pragma thumb reset
