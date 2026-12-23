#include <nitro/types.h>

typedef struct {
    u8 pad0[0x28];
    u32 f28;
    u8 pad2c[4];
    u32 *f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3c[4];
    u32 *f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4c[4];
    u32 *f50;
    u8 pad54[4];
    s32 f58;
    u8 pad5c[4];
    u32 *f60;
    u8 pad64[4];
    s32 f68;
    u8 pad6c[4];
    u32 *f70;
    u8 pad74[4];
    s32 f78;
    u8 pad7c[4];
    u32 f80;
    u32 f84;
    u8 pad88[0xb];
    u8 f93;
    u32 f94;
    u8 pad98[0x34];
    u32 fcc;
    u32 fd0;
    u32 fd4;
    u32 fd8;
    u8 fdc;
    u8 padd[3];
    u32 fe0;
} UnkStruct_02057308;

extern char data_02109544[];
u32 Audio_HashString(const char *);
u32 *Audio_Alloc(u32 size, u32 n, u32 flag);

#pragma thumb on
void iSAL1_AudioManager_InitLists(UnkStruct_02057308 *o)
{
    u32 *p;
    s32 i;
    o->f94 = 0;
    o->f28 = Audio_HashString(data_02109544);
    o->fd4 = 0;
    o->fd8 = 0;
    o->fcc = 0;
    o->fd0 = 0;
    p = Audio_Alloc(4, 0xc8, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->f60 = p;
    for (i = 0; i < 0xc8; i++) {
        o->f60[i] = 0;
    }
    o->f68 = 0xc8;
    p = Audio_Alloc(4, 0x18, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->f30 = p;
    for (i = 0; i < 0x18; i++) {
        o->f30[i] = 0;
    }
    o->f38 = 0x18;
    p = Audio_Alloc(4, 8, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->f70 = p;
    for (i = 0; i < 8; i++) {
        o->f70[i] = 0;
    }
    o->f78 = 8;
    p = Audio_Alloc(4, 0xc, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->f40 = p;
    for (i = 0; i < 0xc; i++) {
        o->f40[i] = 0;
    }
    o->f48 = 0xc;
    p = Audio_Alloc(4, 8, 0);
    if (p != NULL) {
        *p = 0;
    }
    o->f50 = p;
    for (i = 0; i < 8; i++) {
        o->f50[i] = 0;
    }
    o->f58 = 8;
    o->fdc = 0;
    o->f80 = 0;
    o->f84 = 0;
    o->fe0 = 0;
    o->f93 = 100;
}
#pragma thumb reset
