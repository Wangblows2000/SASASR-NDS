#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *f38;      /* 0x38 */
    u8 pad3c[4];
    u16 h40;        /* 0x40 */
    u8 pad42[0xf];
    u8 f51;         /* 0x51 */
    u8 pad52[7];
    u8 f59;         /* 0x59 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
void DWCUtilSound_PlaySe(s32 a);
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 c, s32 d);
void DWCUtilApList_ScrollDownTask(void);

void DWCUtilApList_StartScrollDown(void) {
    if (sState_util_ap_list.f2 == sState_util_ap_list.obj->h40 || sState_util_ap_list.obj->f51 <= 4) {
        if (sState_util_ap_list.obj->f59 == 0) {
            DWCUtilSound_PlaySe(9);
            sState_util_ap_list.obj->f59 = 1;
        }
    } else {
        DWCUtilSound_PlaySe(0x13);
        sState_util_ap_list.obj->f38 = DWCUtilTask_Add(0, DWCUtilApList_ScrollDownTask, 0, 0x78);
    }
}

#pragma thumb reset
