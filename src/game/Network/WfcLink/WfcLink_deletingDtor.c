/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWfcLinkState[];
s32 NetPacketHeap_dtor();
s32 NetLink_dtorBase();
s32 _ZdlPv();

s32 WfcLink_deletingDtor(s32 p0) {
    *(u32 *)((u8 *)sWfcLinkState + 0x4) = 0;
    NetPacketHeap_dtor(((u8 *)p0 + 0x3194), 0);
    NetLink_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
