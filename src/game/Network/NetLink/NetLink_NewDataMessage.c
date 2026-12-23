#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 size;
} UnkMsg_020434d8;

extern s32 sNetMessageCount;
UnkMsg_020434d8 *NetHeap_Alloc(void *heap, u32 a, u16 size);

UnkMsg_020434d8 *NetLink_NewDataMessage(u8 *o, u16 size, u16 b)
{
    UnkMsg_020434d8 *m;
    sNetMessageCount++;
    m = NetHeap_Alloc(*(void **)(o + 8), b + 4, size + 0x14);
    m->size = size;
    m->f0 = b;
    return m;
}

#pragma thumb reset
