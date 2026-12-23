#include <nitro/types.h>

extern const u8 sVolumeTable_snd_util[];

#pragma thumb on
u16 SND_CalcChannelVolume(s32 db) {
    u8 vol;
    s32 shift;
    if (db < -723) {
        db = -723;
    } else if (db > 0) {
        db = 0;
    }
    vol = sVolumeTable_snd_util[(u32)(db + 723)];
    if (db < -240) {
        shift = 3;
    } else if (db < -120) {
        shift = 2;
    } else if (db < -60) {
        shift = 1;
    } else {
        shift = 0;
    }
    return (u16)((shift << 8) | vol);
}
#pragma thumb reset
