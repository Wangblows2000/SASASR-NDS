#include <nitro/types.h>

typedef struct {
    u8 _0[0x3c];
    u32 tab[1];
} UnkStruct_020d9b08;

void SNDi_LockMutex(void);
void SNDi_UnlockMutex(void);

#pragma thumb on
void *SND_GetWaveDataAddress(UnkStruct_020d9b08 *p, u32 idx) {
    u32 off;
    SNDi_LockMutex();
    off = p->tab[idx];
    if (off != 0) {
        if (off < 0x2000000) {
            off = (u32)((u8 *)p + off);
        }
    } else {
        off = 0;
    }
    SNDi_UnlockMutex();
    return (void *)off;
}
#pragma thumb reset
