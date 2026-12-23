#include <nitro/types.h>

typedef struct {
    s16 note[16];
    u32 x20;
} W187SndTrk;

/* Sound work area shared with the ARM7: the header words are volatile. */
typedef struct {
    volatile u32 x0;
    volatile u32 x4;
    volatile u16 x8;
    volatile u16 xa;
    u8 pad[0x14];
    W187SndTrk trk[16];
    s16 x260[16];
} W187SndShared;

void DC_FlushRange(void *p, u32 size);

#pragma thumb on
void SNDi_InitSharedWork(W187SndShared *p) {
    s32 i, j;

    p->x4 = 0;
    p->x8 = 0;
    p->xa = 0;
    p->x0 = 0;
    for (i = 0; i < 16; i++) {
        p->trk[i].x20 = 0;
        for (j = 0; j < 16; j++) {
            p->trk[i].note[j] = -1;
        }
    }
    for (i = 0; i < 16; i++) {
        p->x260[i] = -1;
    }
    DC_FlushRange(p, sizeof(W187SndShared));
}
#pragma thumb reset
