#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *vt;
    u8 pad4[4];
    u32 f8;
    u8 padc[0x1fc];
    u32 f208;
    u32 f20c;
    u8 f210;
    u8 f211;
    u8 f212;
} UnkStruct_020218c4;

extern u8 data_021056f0[];
extern u8 data_0210531c[];

static inline void BaseInit_020218c4(UnkStruct_020218c4 *p) {
    p->vt = data_021056f0;
    p->f8 = 0;
    p->f208 = 0;
    p->f210 = 0;
    p->f20c = 0;
    p->f211 = 0;
    p->f212 = 0;
}

UnkStruct_020218c4 *func_020218c4(UnkStruct_020218c4 *p) {
    BaseInit_020218c4(p);
    p->vt = data_0210531c;
    return p;
}

#pragma thumb reset
