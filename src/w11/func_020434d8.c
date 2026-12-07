#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 size;
} UnkMsg_020434d8;

extern s32 data_02117834;
UnkMsg_020434d8 *func_02043668(void *heap, u32 a, u16 size);

UnkMsg_020434d8 *func_020434d8(u8 *o, u16 size, u16 b)
{
    UnkMsg_020434d8 *m;
    data_02117834++;
    m = func_02043668(*(void **)(o + 8), b + 4, size + 0x14);
    m->size = size;
    m->f0 = b;
    return m;
}

#pragma thumb reset
