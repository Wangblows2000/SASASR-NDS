#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f6ac[];
extern char data_0210f6b0[];

BOOL func_0209ed60(W34GBuf *b, const char *key, const char *value) {
    BOOL ret = FALSE;
    if (!func_0209ebc0(b, key, 0)) {
        return ret;
    }
    if (!func_0209ebc0(b, data_0210f6ac, 2)) {
        return ret;
    }
    if (!func_0209ebc0(b, value, 0)) {
        return ret;
    }
    if (func_0209ebc0(b, data_0210f6b0, 2)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
