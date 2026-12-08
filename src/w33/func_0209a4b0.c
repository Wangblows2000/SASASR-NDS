#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

BOOL func_0209a4b0(u32 v) {
    if (data_02120d5c == NULL || v == 0) {
        return FALSE;
    }
    data_02120d5c->unk724 = v;
    return TRUE;
}

#pragma thumb reset
