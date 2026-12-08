#include <nitro/types.h>

#pragma thumb on

u16 func_020de874(void);

typedef struct {
    u8 pad0[6];
    u16 channel;
} UnkStruct_020d3050;

BOOL func_020d3050(UnkStruct_020d3050 *p) {
    u16 mask = func_020de874();
    u16 n;
    u16 bit;
    u16 cur;
    if (mask == 0) {
        return FALSE;
    }
    cur = p->channel;
    n = 0;
    bit = cur;
    for (; n < 16;) {
        if ((mask & bit) && cur != bit) {
            p->channel = bit;
            break;
        }
        n++;
        bit = (bit == 0) ? 1 : (bit << 1);
    }
    return TRUE;
}

#pragma thumb reset
