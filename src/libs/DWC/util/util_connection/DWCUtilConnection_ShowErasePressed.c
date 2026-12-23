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
    u8 f0;
    u8 pad1[3];
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

extern UnkStruct_0212032c sState_util_connection;
extern UnkPos_020fdb98 kIconPos_util_connection[];
extern UnkPos_020fdb98 data_020fdb9a[];
void *DWCUtilObj_GetOam(void *p, s32 a);
void DWCUtilCell_CopyToOam(s32 a, s32 b, void *c);
void DWCUtilObj_SetPosition(void *p, s32 a, s32 x, s32 y);
void DWCUtilObj_SetPriority(void *p, s32 a, s32 b);

void DWCUtilConnection_ShowErasePressed(void) {
    s32 j = sState_util_connection.f0 - 4;
    s32 k;
    DWCUtilCell_CopyToOam(0, 0x32, DWCUtilObj_GetOam(sState_util_connection.f4->f10[j], 0));
    k = j + 3;
    DWCUtilObj_SetPosition(sState_util_connection.f4->f10[j], -1, kIconPos_util_connection[k].x, data_020fdb9a[k].x);
    DWCUtilObj_SetPriority(sState_util_connection.f4->f10[j], -1, 3);
}

#pragma thumb reset
