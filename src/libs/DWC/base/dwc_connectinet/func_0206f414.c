#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

/* Original falls off the end on the false path (r0 = code either way). */
s32 func_0206f414(s32 code) {
    if (sInet_dwc_connectinet.conn != NULL && code >= 0x10c0 && code <= 0xffff) {
        return code;
    }
}

#pragma thumb reset
