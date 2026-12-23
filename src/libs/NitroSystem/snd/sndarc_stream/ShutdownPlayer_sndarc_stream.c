/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FreeChannel();
extern u8 data_021288d0[];
s32 RemoveCommandByPlayer();
extern u8 sState_sndarc_stream[];
s32 FreePlayer();

void ShutdownPlayer_sndarc_stream(s32 p0) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x118) << 0x1f) >> 0x1f);
    if (t0 != 0) {
        FreeChannel(p0, t0);
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x170))(p0, *(u32 *)((u8 *)p0 + 0x170));
        RemoveCommandByPlayer(data_021288d0, p0);
        s32 t1 = *(u32 *)((u8 *)sState_sndarc_stream + 0x4);
        if (t1 != 0) {
            RemoveCommandByPlayer((t1 + 0x10e0), p0);
        }
        FreePlayer(p0);
    }
}

#pragma thumb reset
