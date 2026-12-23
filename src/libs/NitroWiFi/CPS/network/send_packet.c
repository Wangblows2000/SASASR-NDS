/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 kSnapHeader_network[];
s32 MI_CpuCopy();
s32 WCM_SendDCFData();
extern u8 wfailed[];

void send_packet(s32 p0, s32 p1, s32 p2, s32 p3) {
    MI_CpuCopy(kSnapHeader_network, ((u8 *)p0 + 0x6), 6);
    s32 t0 = WCM_SendDCFData(p0, ((u8 *)p0 + 0x6), ((u8 *)p1 + -0x6), p2, p3);
    s32 v1 = 1;
    if (t0 >= 0) {
        v1 = 0;
    }
    *(u8 *)wfailed = v1;
}

#pragma thumb reset
