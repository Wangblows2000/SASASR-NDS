#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f6ac[];
extern char data_0210f6b0[];

BOOL ghiAppendHeaderToBuffer(W34GBuf *b, const char *key, const char *value) {
    BOOL ret = FALSE;
    if (!ghiAppendDataToBuffer(b, key, 0)) {
        return ret;
    }
    if (!ghiAppendDataToBuffer(b, data_0210f6ac, 2)) {
        return ret;
    }
    if (!ghiAppendDataToBuffer(b, value, 0)) {
        return ret;
    }
    if (ghiAppendDataToBuffer(b, data_0210f6b0, 2)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
