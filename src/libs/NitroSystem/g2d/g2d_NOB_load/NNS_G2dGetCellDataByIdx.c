#include <nitro/types.h>
typedef struct { u16 count; u16 flags; u8 *data; } UnkStruct_020c120c;
#pragma thumb on
void *NNS_G2dGetCellDataByIdx(UnkStruct_020c120c *p, u32 i) {
    if (i >= p->count) return 0;
    if (p->flags & 1) return p->data + i * 16;
    return p->data + i * 8;
}
#pragma thumb reset
