#ifndef W187_SNDBANK_H
#define W187_SNDBANK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

struct W187WaveArc;

typedef struct W187WaveArcLink {
    struct W187WaveArc *arc;
    struct W187WaveArcLink *next;
} W187WaveArcLink;

typedef struct W187WaveArc {
    u8 hdr[0x18];
    W187WaveArcLink *topLink; /* 0x18 */
} W187WaveArc;

typedef struct {
    u8 hdr[0x18];
    W187WaveArcLink link[4];  /* 0x18 */
} W187Bank;

void SNDi_LockMutex(void);
void SNDi_UnlockMutex(void);
void DC_StoreRange(void *p, u32 size);

#ifdef __cplusplus
}
#endif
#endif
