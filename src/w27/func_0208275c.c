#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 attr01;
    u16 attr2;
} UnkOam_0208275c;

typedef struct {
    u8 pad[0x26];
    u16 h26;
    u8 f28;
    u8 pad29;
} UnkEntry_0208275c;

typedef struct {
    UnkEntry_0208275c *entries; /* 0x00 */
    u8 pad4[0xc];
    UnkOam_0208275c *oamA[5];   /* 0x10 */
    UnkOam_0208275c *oamB[5];   /* 0x24 */
    u8 pad38[8];
    u16 h40;                    /* 0x40 */
    u16 tab42[3];               /* 0x42 */
    u16 tab48[4];               /* 0x48 */
    u8 pad50;
    u8 f51;                     /* 0x51 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;

void func_0208275c(s32 idx, s32 slot) {
    UnkOam_0208275c *oam;
    if (idx < data_021202f8.obj->f51) {
        oam = data_021202f8.obj->oamA[slot];
        oam->attr2 = (oam->attr2 & ~0x3ff) | data_021202f8.obj->tab42[data_021202f8.obj->entries[idx].f28];
        oam = data_021202f8.obj->oamB[slot];
        oam->attr2 = (oam->attr2 & ~0x3ff) | data_021202f8.obj->tab48[data_021202f8.obj->entries[idx].h26];
    }
}

#pragma thumb reset
