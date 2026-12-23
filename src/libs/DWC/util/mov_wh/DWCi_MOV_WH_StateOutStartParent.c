#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u8 pada[0x10 - 0xa];
    u16 f10;
} UnkMsg_0208aec8;

extern u8 data_0210e77c[];
extern u8 data_0210e7a8[];
extern u8 data_0210e7d4[];

s32 WM_Disconnect(s32 a, s32 aid);
BOOL DWCi_MOV_WH_StateInStartParentMP(void);

void DWCi_MOV_WH_StateOutStartParent(UnkMsg_0208aec8 *msg) {
    u16 bit = 1 << msg->f10;
    s32 r;

    if (msg->f2 != 0) {
        DWCi_MOV_WH_SetError(msg->f2);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    switch (msg->f8) {
    case 7:
        if (sState_mov_wh.log) {
            sState_mov_wh.log(0x08000000, data_0210e77c, msg->f10);
        }
        if (sState_mov_wh.f4->f4c && !sState_mov_wh.f4->f4c(msg)) {
            r = WM_Disconnect(0, msg->f10);
            if (r != 2) {
                DWCi_MOV_WH_SetError(r);
                DWCi_MOV_WH_ChangeSysState(9);
            }
            return;
        }
        sState_mov_wh.f4->f52 |= bit;
        break;
    case 9:
        if (sState_mov_wh.log) {
            sState_mov_wh.log(0x08000000, data_0210e7a8, msg->f10);
        }
        sState_mov_wh.f4->f52 &= (u16)~bit;
        break;
    case 0:
        if (!DWCi_MOV_WH_StateInStartParentMP()) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
        break;
    default:
        if (sState_mov_wh.log) {
            sState_mov_wh.log(0x08000000, data_0210e7d4, msg->f8);
        }
        break;
    case 2:
        break;
    }
}

#pragma thumb reset
