#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u16 len;
    u8 pad6[0x18 - 6];
    u16 interval;
    u8 pad1a[0x32 - 0x1a];
    u16 channel;
} UnkStruct_020dec80;

BOOL WmCheckParentParameter(UnkStruct_020dec80 *p) {
    if (p->len > 0x70) {
        return FALSE;
    }
    if (p->interval < 10 || p->interval > 1000) {
        return FALSE;
    }
    if (p->channel < 1 || p->channel > 14) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
