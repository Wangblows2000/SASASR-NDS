#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xd8];
    s32 hist[10];
    s32 idx;
} UnkStruct_020b168c;

BOOL qr_got_recent_message(UnkStruct_020b168c *c, s32 v) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (v == c->hist[i]) {
            return TRUE;
        }
    }
    i = (c->idx + 1) % 10;
    c->idx = i;
    c->hist[i] = v;
    return FALSE;
}

#pragma thumb reset
