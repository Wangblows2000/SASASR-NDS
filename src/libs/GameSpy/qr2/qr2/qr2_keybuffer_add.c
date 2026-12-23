#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x100];
    s32 n;
} UnkStruct_020b0c78;

BOOL qr2_keybuffer_add(UnkStruct_020b0c78 *b, s32 v) {
    s32 n = b->n;
    if (n >= 0xfe) {
        return FALSE;
    }
    if (v < 1 || v > 0xfe) {
        return FALSE;
    }
    b->n = n + 1;
    b->data[n] = v;
    return TRUE;
}

#pragma thumb reset
