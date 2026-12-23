#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 *f0;
    u32 vals[1];
} UnkStruct_020208e0;

void RacerCounters_Set(UnkStruct_020208e0 *p, s32 idx, u32 val, BOOL force) {
    if (force || p->f0[0xacc] == 0) {
        p->vals[idx] = val;
    }
}

#pragma thumb reset
