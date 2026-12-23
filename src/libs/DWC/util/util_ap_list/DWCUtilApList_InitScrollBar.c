#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    u16 h40;        /* 0x40 */
    u8 pad42[0xf];
    u8 f51;         /* 0x51 */
    u8 f52;
    u8 f53;         /* 0x53 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
s32 FX_DivS32(s32 a, s32 b);
void DWCUtilScrollBar_Create(s32 mode, s32 a, s32 b, s32 c, s32 d);

void DWCUtilApList_InitScrollBar(void) {
    s32 mode;
    s32 val = 0;
    sState_util_ap_list.obj->h40 = (sState_util_ap_list.obj->f51 - 4) * 0x1c;
    if (sState_util_ap_list.obj->f51 <= 4) {
        mode = 0;
        sState_util_ap_list.obj->f53 = 0;
    } else if (sState_util_ap_list.obj->f51 <= 8) {
        mode = 1;
        sState_util_ap_list.obj->f53 = 0x1f;
    } else {
        mode = 2;
        sState_util_ap_list.obj->f53 = 0x37;
    }
    if (mode != 0) {
        val = FX_DivS32(sState_util_ap_list.f2 * sState_util_ap_list.obj->f53, sState_util_ap_list.obj->h40);
    }
    DWCUtilScrollBar_Create(mode, 0x55, 0xec, 0x3f, val);
}

#pragma thumb reset
