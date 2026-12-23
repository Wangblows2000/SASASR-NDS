/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLSocketParamTCP[];
s32 SOCL_CreateSocket();
extern u8 SOCLSocketParamUDP[];

void SOC_Socket(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        SOCL_CreateSocket(SOCLSocketParamTCP);
        return;
    }
    SOCL_CreateSocket(SOCLSocketParamUDP);
}

#pragma thumb reset
