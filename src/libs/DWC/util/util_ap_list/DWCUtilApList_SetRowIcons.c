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

extern UnkStruct_021202f8 sState_util_ap_list;

void DWCUtilApList_SetRowIcons(s32 idx, s32 slot) {
    UnkOam_0208275c *oam;
    if (idx < sState_util_ap_list.obj->f51) {
        oam = sState_util_ap_list.obj->oamA[slot];
        oam->attr2 = (oam->attr2 & ~0x3ff) | sState_util_ap_list.obj->tab42[sState_util_ap_list.obj->entries[idx].f28];
        oam = sState_util_ap_list.obj->oamB[slot];
        oam->attr2 = (oam->attr2 & ~0x3ff) | sState_util_ap_list.obj->tab48[sState_util_ap_list.obj->entries[idx].h26];
    }
}

#pragma thumb reset
