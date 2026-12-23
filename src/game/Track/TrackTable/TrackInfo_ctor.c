#include <nitro/types.h>

typedef struct {
    char name[0x14];
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 f20;
} UnkStruct_02033e7c;

char *STD_CopyString(char *d, const char *s);

#pragma thumb on

UnkStruct_02033e7c *TrackInfo_ctor(UnkStruct_02033e7c *p, const char *name, s32 a, s32 b, s32 c, u8 d)
{
    p->f14 = a;
    p->f18 = b;
    p->f1c = c;
    p->f20 = d;
    STD_CopyString(p->name, name);
    return p;
}

#pragma thumb reset
