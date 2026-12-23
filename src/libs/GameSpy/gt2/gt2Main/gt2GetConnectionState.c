#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    s32 state;
} UnkStruct_020ad734;

s32 gt2GetConnectionState(UnkStruct_020ad734 *p) {
    s32 s = p->state;
    if (s < 5) {
        return 0;
    }
    if (s == 5) {
        return 1;
    }
    if (s == 6) {
        return 2;
    }
    return 3;
}

#pragma thumb reset
