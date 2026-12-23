/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetEventQueue_New();
s32 NetEventQueue_Push();

void WfcLink_ForceError(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x31b6) = 1;
    s32 t0 = NetEventQueue_New(*(u32 *)((u8 *)p0 + 0xc), 0xd, 8);
    *(u32 *)((u8 *)t0 + 0xc) = 0xcb20;
    *(u32 *)((u8 *)t0 + 0x10) = 6;
    NetEventQueue_Push(*(u32 *)((u8 *)p0 + 0xc), t0);
}

#pragma thumb reset
