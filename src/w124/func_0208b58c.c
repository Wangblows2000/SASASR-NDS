#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern BOOL func_0208b5ec(void);

BOOL func_0208b58c(void) {
    data_02120380.ctx->f12a4 = 0;
    data_02120380.ctx->f12a0 = 0;
    data_02120380.ctx->f48 = 0;
    data_02120380.ctx->f50 = 0;
    data_02120380.ctx->f52 = 1;
    data_02120380.ctx->err = 0;
    data_02120380.ctx->f0 = 0;
    data_02120380.ctx->f4 = 0;
    data_02120380.ctx->f4c = 0;
    switch (func_0208b5ec()) {
    case FALSE:
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
