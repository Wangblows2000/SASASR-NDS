#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4[3];
    void *f10[3];
} UnkWork_02086ba8;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_02086ba8 *f4;
} UnkStruct_02086ba8;

typedef struct {
    u16 v;
    u16 pad;
} UnkPos_02086ba8;

extern UnkStruct_02086ba8 sState_util_connection;
extern UnkPos_02086ba8 kIconPos_util_connection[];
extern UnkPos_02086ba8 data_020fdb9a[];

s32 DWCUtilMessageBox_GetResult(void);
void DWCUtilSound_PlaySe(s32 se);
void DWCUtilConfig_EraseSlot(s32 a);
s32 DWCUtilObj_GetOam(void *p, s32 a);
void DWCUtilCell_CopyToOam(s32 a, s32 b, s32 c);
void DWCUtilObj_SetPosition(void *p, s32 a, s32 x, s32 y);
void DWCUtilObj_SetPriority(void *p, s32 a, s32 b);
void DWCUtilObj_Destroy(void *p);
void DWCUtilMessageBox_Close(void);
void DWCUtilConnection_WaitMessageClosed(void);

void DWCUtilConnection_WaitEraseResult(void) {
    s32 idx = sState_util_connection.f0 - 4;

    switch (DWCUtilMessageBox_GetResult()) {
    case 1:
        DWCUtilSound_PlaySe(0xe);
        DWCUtilConfig_EraseSlot(idx);
        DWCUtilCell_CopyToOam(0, 0x56, DWCUtilObj_GetOam(sState_util_connection.f4->f4[idx], 0));
        DWCUtilObj_SetPosition(sState_util_connection.f4->f4[idx], -1, kIconPos_util_connection[idx].v, data_020fdb9a[idx].v);
        DWCUtilObj_SetPriority(sState_util_connection.f4->f4[idx], -1, 3);
        DWCUtilObj_Destroy(sState_util_connection.f4->f10[idx]);
        sState_util_connection.f4->f10[idx] = NULL;
        break;
    case 0:
        DWCUtilSound_PlaySe(7);
        DWCUtilCell_CopyToOam(0, 0x11, DWCUtilObj_GetOam(sState_util_connection.f4->f10[idx], 0));
        DWCUtilObj_SetPosition(sState_util_connection.f4->f10[idx], -1, kIconPos_util_connection[(u32)(idx + 3)].v, data_020fdb9a[(u32)(idx + 3)].v);
        DWCUtilObj_SetPriority(sState_util_connection.f4->f10[idx], -1, 3);
        break;
    default:
        return;
    }
    DWCUtilMessageBox_Close();
    DWCUtil_SetState(DWCUtilConnection_WaitMessageClosed);
}

#pragma thumb reset
