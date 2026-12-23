#include <nitro/types.h>

typedef struct {
    u8 _0[0x3c];
    u32 tab[1];
} UnkStruct_020d9ae8;

void SNDi_LockMutex(void);
void SNDi_UnlockMutex(void);
void DC_StoreRange(void *p, u32 size);

#pragma thumb on
void SND_SetWaveDataAddress(UnkStruct_020d9ae8 *p, u32 idx, u32 val) {
    SNDi_LockMutex();
    p->tab[idx] = val;
    DC_StoreRange(&p->tab[idx], 4);
    SNDi_UnlockMutex();
}
#pragma thumb reset
