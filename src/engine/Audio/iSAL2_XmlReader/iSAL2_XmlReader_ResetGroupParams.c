#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8cc];
    s32 f8cc;
    s32 f8d0;
    s32 f8d4;
    u8 f8d8;
    u8 f8d9;
    u8 f8da;
    u8 pad8db;
    s32 f8dc;
    s32 f8e0;
    s32 f8e4;
    u8 f8e8;
    u8 pad8e9[3];
    s32 f8ec;
    u8 pad8f0[0x900 - 0x8f0];
    s32 f900;
    u8 pad904[0x910 - 0x904];
    s32 f910;
    s32 f914;
    s32 f918;
} UnkStruct_0205b714;

void iSAL2_XmlReader_ResetGroupParams(UnkStruct_0205b714 *p) {
    s32 i;
    p->f8cc = 1;
    p->f8d0 = 0;
    p->f8d4 = 1;
    p->f8d8 = 0;
    p->f8d9 = 100;
    p->f8da = 1;
    p->f8dc = 0;
    p->f8e0 = 0x3e8000;
    p->f8e4 = 0;
    p->f8e8 = 1;
    p->f8ec = 0x3e8000;
    for (i = 0; i < 4; i++) {
        p->f900 = i * 0x3e8000;
        if (i == 0 || i == 3) {
            p->f910 = 0;
        } else {
            p->f910 = 0x1000;
        }
    }
    p->f910 = 0;
    p->f914 = 0;
    p->f918 = 0;
}

#pragma thumb reset
