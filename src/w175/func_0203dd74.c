#include <nitro/types.h>

extern u8 data_02107fe0[];

typedef struct {
    void *vt;
    u8 pad4[0x40];
    s32 f44;
    s32 f48;
} UnkStruct_0203dd74;

void *func_0203d228(void *p, s32 a, s32 b, s32 c);

#pragma thumb on
UnkStruct_0203dd74 *func_0203dd74(UnkStruct_0203dd74 *p, s32 a, s32 b, s32 c, s32 d)
{
    func_0203d228(p, a, b, c);
    p->vt = data_02107fe0;
    p->f44 = d;
    p->f48 = 0;
    return p;
}
#pragma thumb reset
