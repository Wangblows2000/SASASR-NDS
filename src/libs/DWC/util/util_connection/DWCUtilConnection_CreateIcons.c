#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
} UnkPos_020fdb98;

typedef struct {
    void *f0;
    void *f4[3];    /* 0x04 */
    void *f10[3];   /* 0x10 */
} UnkWork_0212032c;

typedef struct {
    u32 f0;
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

extern UnkStruct_0212032c sState_util_connection;
extern u8 kIconCells_util_connection[];
extern UnkPos_020fdb98 kIconPos_util_connection[];
s32 DWCUtilConfig_GetStatus(s32 i);
void *DWCUtilCell_CreateObj(s32 a, s32 b, s32 c);
void DWCUtilObj_SetPosition(void *p, s32 a, s32 x, s32 y);
void DWCUtilObj_SetPriority(void *p, s32 a, s32 b);

void DWCUtilConnection_CreateIcons(void) {
    s32 i;
    s32 sel;
    s32 j;
    for (i = 0; i < 3; i++) {
        sel = DWCUtilConfig_GetStatus(i);
        if (sel == 0xff) {
            sel = 3;
        } else {
            sState_util_connection.f4->f10[i] = DWCUtilCell_CreateObj(0, 0x11, 1);
            j = i + 3;
            DWCUtilObj_SetPosition(sState_util_connection.f4->f10[i], -1, kIconPos_util_connection[j].x, kIconPos_util_connection[j].y);
            DWCUtilObj_SetPriority(sState_util_connection.f4->f10[i], -1, 3);
        }
        sState_util_connection.f4->f4[i] = DWCUtilCell_CreateObj(0, kIconCells_util_connection[sel], 1);
        DWCUtilObj_SetPosition(sState_util_connection.f4->f4[i], -1, kIconPos_util_connection[i].x, kIconPos_util_connection[i].y);
        DWCUtilObj_SetPriority(sState_util_connection.f4->f4[i], -1, 3);
    }
}

#pragma thumb reset
