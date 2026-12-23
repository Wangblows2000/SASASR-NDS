/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 mgr_gfd_LinkedListPlttVramMan[];
extern u8 data_02124168[];
s32 NNSi_GfdFreeLnkVram();

s32 NNS_GfdFreeLnkPlttVram(s32 p0) {
    s32 t0 = NNSi_GfdFreeLnkVram(mgr_gfd_LinkedListPlttVramMan, data_02124168, ((u32)((s32)p0 << 0x10) >> 0xd), (((u32)(0xffff0000 & (s32)p0) >> 0x10) << 3));
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
