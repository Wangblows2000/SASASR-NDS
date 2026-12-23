#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} UnkMsg_0208b010;

extern u8 data_0210e7f4[];
extern u8 data_0210e7d4[];

BOOL DWCi_MOV_WH_StateInStartParentKeyShare(void);
s32 WM_StartDataSharing(void *p, s32 a, s32 b, s32 c, s32 d);

void DWCi_MOV_WH_StateOutStartParentMP(UnkMsg_0208b010 *msg) {
    s32 r;

    if (msg->f2 != 0) {
        DWCi_MOV_WH_SetError(msg->f2);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    switch (msg->f4) {
    case 10:
        if (sState_mov_wh.f4->f44 == 2) {
            if (sState_mov_wh.f4->f40 == 4) {
                if (!DWCi_MOV_WH_StateInStartParentKeyShare()) {
                    if (sState_mov_wh.log) {
                        sState_mov_wh.log(0x08000000, data_0210e7f4);
                    }
                    DWCi_MOV_WH_ChangeSysState(9);
                }
                return;
            }
            if (sState_mov_wh.f4->f40 == 6) {
                return;
            }
        } else if (sState_mov_wh.f4->f44 == 4) {
            r = WM_StartDataSharing((u8 *)sState_mov_wh.f4 + 0x13e0, 0xd, 7, 0x44, 1);
            if (r) {
                DWCi_MOV_WH_SetError(r);
                DWCi_MOV_WH_ChangeSysState(9);
                return;
            }
            DWCi_MOV_WH_ChangeSysState(5);
            return;
        }
        DWCi_MOV_WH_ChangeSysState(4);
        return;
    case 11:
        break;
    case 12:
    case 13:
    default:
        if (sState_mov_wh.log) {
            sState_mov_wh.log(0x08000000, data_0210e7d4, msg->f4);
        }
        break;
    }
}

#pragma thumb reset
