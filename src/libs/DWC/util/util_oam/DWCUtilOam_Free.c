#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
} UnkStruct_021203c8;

extern UnkStruct_021203c8 *sWork_util_oam;
extern void DWCUtilStack_Push(void *q, void *p);

void DWCUtilOam_Free(u32 *o) {
    s32 idx = 0;
    *o = (*o & 0xc1fffcff) | 0x200;
    if ((u8 *)o >= sWork_util_oam->pools[1]) {
        idx = 1;
    }
    DWCUtilStack_Push(sWork_util_oam->queues[idx], o);
}

#pragma thumb reset
