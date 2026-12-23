#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

typedef struct {
    u16 f0;
    u16 err;
} UnkArg_0208add8;

extern BOOL DWCi_MOV_WH_StateInSetParentWEPKey(void);
extern BOOL DWCi_MOV_WH_StateInStartParent(void);

void DWCi_MOV_WH_StateOutSetParentParam(UnkArg_0208add8 *arg) {
    if (arg->err != 0) {
        DWCi_MOV_WH_SetError(arg->err);
        DWCi_MOV_WH_ChangeSysState(9);
        return;
    }
    if (sState_mov_wh.ctx->f13ac != 0) {
        if (!DWCi_MOV_WH_StateInSetParentWEPKey()) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
    } else {
        if (!DWCi_MOV_WH_StateInStartParent()) {
            DWCi_MOV_WH_ChangeSysState(9);
        }
    }
}

#pragma thumb reset
