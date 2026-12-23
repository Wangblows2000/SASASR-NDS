#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 type;
    u8 pad1;
    u16 a;
    u16 b;
} UnkStruct_020d48a0;

u8 *MBi_MakeParentSendBuffer(const UnkStruct_020d48a0 *src, u8 *dst) {
    u8 *p = dst;
    *p++ = src->type;
    switch (src->type) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        break;
    case 4:
        *p++ = src->a;
        *p++ = (src->a & 0xff00) >> 8;
        *p++ = src->b;
        *p++ = (src->b & 0xff00) >> 8;
        break;
    default:
        return NULL;
    }
    return p;
}

#pragma thumb reset
