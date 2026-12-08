#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

typedef struct {
    u16 f0;
    u16 err;
} UnkArg_0208add8;

extern BOOL func_0208ae20(void);
extern BOOL func_0208ae88(void);

void func_0208add8(UnkArg_0208add8 *arg) {
    if (arg->err != 0) {
        func_0208ad94(arg->err);
        func_0208ad44(9);
        return;
    }
    if (data_02120380.ctx->f13ac != 0) {
        if (!func_0208ae20()) {
            func_0208ad44(9);
        }
    } else {
        if (!func_0208ae88()) {
            func_0208ad44(9);
        }
    }
}

#pragma thumb reset
