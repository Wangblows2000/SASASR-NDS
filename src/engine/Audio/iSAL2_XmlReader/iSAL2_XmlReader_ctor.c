#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vtbl;
    u8 pad4[0x810 - 4];
    u32 f810;
    u32 f814;
    u32 f818[4];
    u32 f828[4];
    u8 f838[4];
    u8 pad83c[0x8d0 - 0x83c];
    u32 f8d0;
} UnkStruct_0205aa14;

extern u8 iSAL2_XmlReader_vtable[];

void iSAL1_XmlReader_ctor(UnkStruct_0205aa14 *p);

UnkStruct_0205aa14 *iSAL2_XmlReader_ctor(UnkStruct_0205aa14 *p) {
    s32 i;
    iSAL1_XmlReader_ctor(p);
    p->vtbl = iSAL2_XmlReader_vtable;
    p->f810 = 0;
    p->f814 = 0;
    p->f8d0 = 0;
    for (i = 0; i < 4; i++) {
        p->f818[i] = 0;
        p->f828[i] = 0;
        p->f838[i] = 0;
    }
    return p;
}

#pragma thumb reset
