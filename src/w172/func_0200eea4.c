#include <nitro/types.h>

extern u8 data_02103ef4[];

typedef struct {
    void *vt;
    u8 pad[0x3c];
    s32 f40;
    s32 f44;
    u8 b48;
    u8 pad49[3];
    s32 f4c;
} UnkStruct_0200eea4;

#pragma thumb on
void func_0200eea4(UnkStruct_0200eea4 *p)
{
    p->vt = data_02103ef4;
    p->f40 = 0;
    p->f44 = -1;
    p->b48 = 0;
    p->f4c = 0;
}
#pragma thumb reset
