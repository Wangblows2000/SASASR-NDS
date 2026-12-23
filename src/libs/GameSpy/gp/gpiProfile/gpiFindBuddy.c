#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 key;
    void *found;
} UnkStruct_020a9ee0;

s32 gpiCheckForBuddy(s32 p0, u8 *p1, u8 *p2);
BOOL gpiProfileMap(void *p, void *cb, void *arg);

void *gpiFindBuddy(void *p, s32 key) {
    UnkStruct_020a9ee0 s;
    s.key = key;
    s.found = NULL;
    gpiProfileMap(p, gpiCheckForBuddy, &s);
    return s.found;
}

#pragma thumb reset
