#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

typedef struct {
    u16 f0;
    u16 err;
    u8 pad4[4];
    u16 ch;
    u16 busy;
} UnkArg_0208b408;

extern char data_0210e87c[];
extern u16 DWCi_MOV_WH_StateInMeasureChannel(u16 ch);

void DWCi_MOV_WH_StateOutMeasureChannel(UnkArg_0208b408 *arg) {
    u16 r;
    if (arg->err != 0) {
        DWCi_MOV_WH_SetError(arg->err);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if (sState_mov_wh.cb != 0) {
        sState_mov_wh.cb(0x8000000, data_0210e87c, arg->ch, arg->busy);
    }
    {
        u16 ch = arg->ch;
        u16 busy = arg->busy;
        if (sState_mov_wh.ctx->f5e > busy) {
            sState_mov_wh.ctx->f5e = busy;
            sState_mov_wh.ctx->f60 = 1 << (ch - 1);
        } else if (sState_mov_wh.ctx->f5e == busy) {
            sState_mov_wh.ctx->f60 |= (u16)(1 << (ch - 1));
        }
        r = DWCi_MOV_WH_StateInMeasureChannel(ch + 1);
        if (r == 0x18) {
            DWCi_MOV_WH_ChangeSysState(7);
        } else if (r != 2) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
    }
}

#pragma thumb reset
