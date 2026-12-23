#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern BOOL DWCi_MOV_WH_StateInInitialize(void);

BOOL DWCi_MOV_WH_Initialize(void) {
    sState_mov_wh.ctx->f12a4 = 0;
    sState_mov_wh.ctx->f12a0 = 0;
    sState_mov_wh.ctx->f48 = 0;
    sState_mov_wh.ctx->f50 = 0;
    sState_mov_wh.ctx->f52 = 1;
    sState_mov_wh.ctx->err = 0;
    sState_mov_wh.ctx->f0 = 0;
    sState_mov_wh.ctx->f4 = 0;
    sState_mov_wh.ctx->f4c = 0;
    switch (DWCi_MOV_WH_StateInInitialize()) {
    case FALSE:
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
