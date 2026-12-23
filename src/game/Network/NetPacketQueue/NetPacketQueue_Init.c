#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u8 f18;
} UnkStruct_020412f4;

#pragma thumb on
void NetPacketQueue_Init(UnkStruct_020412f4 *p, u32 a, u32 b, u32 c, u8 d)
{
    p->f14 = a;
    p->f0 = b;
    p->f4 = c;
    p->f18 = d;
    p->f10 = 0;
    p->f8 = 0;
    p->fc = 0;
}
#pragma thumb reset
