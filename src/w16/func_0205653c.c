#include <nitro/types.h>
#include "w16/res.h"

#pragma thumb on

static inline BOOL Busy_0205653c(UnkRes_w16 *r) {
    if (r->loaded == 0) {
        r->loaded = 1;
        return FALSE;
    }
    return TRUE;
}

BOOL func_0205653c(void) {
    BOOL a = Busy_0205653c(data_02118b2c.f14);
    BOOL b = Busy_0205653c(data_02118b2c.f4);
    if (a || b) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
