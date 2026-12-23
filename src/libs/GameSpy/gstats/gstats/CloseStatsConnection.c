/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sXcodeKey_gstats[];
s32 shutdown();
s32 closesocket();
s32 ClosePendingCallbacks();
extern u8 sState_gstats[];
s32 gsifree();

void CloseStatsConnection(void) {
    s32 t0 = *(u32 *)((u8 *)sXcodeKey_gstats + 0x4);
    if (t0 != -1) {
        shutdown(t0, 2);
        closesocket(*(u32 *)((u8 *)sXcodeKey_gstats + 0x4));
    }
    *(u32 *)((u8 *)sXcodeKey_gstats + 0x4) = -1;
    ClosePendingCallbacks(sXcodeKey_gstats, -1);
    s32 t1 = *(u32 *)((u8 *)sState_gstats + 0x28);
    if (t1 != 0) {
        gsifree(t1);
        *(u32 *)((u8 *)sState_gstats + 0x28) = 0;
        *(u32 *)((u8 *)sState_gstats + 0x18) = 0;
        *(u32 *)((u8 *)sState_gstats + 0x8) = 0;
    }
}

#pragma thumb reset
