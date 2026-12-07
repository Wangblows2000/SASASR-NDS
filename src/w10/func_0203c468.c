#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107ee4[];

typedef struct {
    void *vt;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    u8 pad10[0x18];
    u8 f28[0x24];
    u16 f4c;
    u8 pad4e[2];
    s32 f50;
} UnkStruct_0203c468;

void func_020cc6a8(void *);

UnkStruct_0203c468 *func_0203c468(UnkStruct_0203c468 *p) {
    p->f4 = 1;
    p->f8 = -1;
    p->fc = -1;
    p->fe = 0;
    p->vt = data_02107ee4;
    p->ff = 1;
    p->f4c = 0x800;
    p->f50 = 0x1c;
    func_020cc6a8(p->f28);
    return p;
}

#pragma thumb reset
