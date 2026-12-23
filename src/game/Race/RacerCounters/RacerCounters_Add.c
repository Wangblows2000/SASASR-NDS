#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 *f0;
    s32 vals[1];
} UnkStruct_02020900;

void RacerCounters_Add(UnkStruct_02020900 *p, s32 idx, s32 delta) {
    if (p->f0[0xacc] == 0) {
        if ((p->vals[idx] += delta) < 0) {
            p->vals[idx] = 0;
        }
    }
}

#pragma thumb reset
