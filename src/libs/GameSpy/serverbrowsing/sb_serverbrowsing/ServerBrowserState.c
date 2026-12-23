#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[0x38];
    s32 f4c;
} UnkStruct_020b3240;

s32 ServerBrowserState(UnkStruct_020b3240 *m) {
    s32 s;
    if (m->f10 > 0) {
        return 2;
    }
    s = m->f4c;
    if (s == 3 || s == 0) {
        return 1;
    }
    if (s == 1) {
        return 0;
    }
    return 3;
}

#pragma thumb reset
