#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 size;
} UnkMsg_020434b0;

extern s32 sNetMessageCount;
UnkMsg_020434b0 *NetHeap_Alloc(void *heap, u32 a, u16 size);

UnkMsg_020434b0 *NetLink_NewMessage(u8 *o, u16 size)
{
    UnkMsg_020434b0 *m;
    sNetMessageCount++;
    m = NetHeap_Alloc(*(void **)(o + 8), 4, size + 0x14);
    m->size = size;
    m->f0 = 0;
    return m;
}

#pragma thumb reset
