#ifndef W47_VRAMBANK_H
#define W47_VRAMBANK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 lock;
    u16 bank[12];
} W47_VramBanks;

extern W47_VramBanks gGXState;

void GX_VRAMCNT_SetLCDC_(u32 mask);

#ifdef __cplusplus
}
#endif
#endif
