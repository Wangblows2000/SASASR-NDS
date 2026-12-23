/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_ConvertPathToFileID();

void AudioManager_QueueSpeech(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x54);
        if (t0 != 6) {
            s32 t1 = FS_ConvertPathToFileID(((s32)((u8 *)p0 + 0x24) + (t0 << 3)), p1, ((u8 *)p0 + 0x24));
            if (t1 == 0) {
                *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x54) << 3)) + 0x28) = -1;
                return;
            }
            *(u32 *)((u8 *)p0 + 0x54) = (*(u32 *)((u8 *)p0 + 0x54) + 0x1);
        }
    }
}

#pragma thumb reset
