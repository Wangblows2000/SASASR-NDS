#include <nitro/types.h>
#include "libs/DWC/common/dwc_common.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

void DWC_SetCommonKeyValueString(s32 p0, s32 p1, s32 p2, s32 p3) {
    OS_SNPrintf((void *)p2, 0x1000, data_0210eb98, p3, p0, p3, p1);
    strlen((const char *)p2);
}

void DWC_AddCommonKeyValueString(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = (s32)strchr((const char *)p2, 0);
    DWC_SetCommonKeyValueString(p0, p1, t0, p3);
    strlen((const char *)p2);
}

s32 DWC_GetCommonValueString(const char *key, char *out, const char *src, s32 ch) {
    char *p;
    char *q;
    s32 len;
    p = strchr(src, ch);
    if (p == 0) {
        return -1;
    }
    for (;;) {
        if (strncmp(p + 1, key, strlen(key)) == 0 && ((char *)strlen(key))[(u32)p + 1] == ch) {
            break;
        }
        q = strchr(p + 1, ch);
        if (q == 0) {
            return -1;
        }
        p = strchr(q + 1, ch);
        if (p == 0) {
            return -1;
        }
    }
    p = strchr(p + 1, ch);
    if (p == 0) {
        return -1;
    }
    q = strchr(p + 1, ch);
    if (q != 0) {
        len = q - (p + 1);
    } else {
        len = strlen(p + 1);
    }
    if (out == 0) {
        return len;
    }
    strncpy(out, p + 1, len);
    out[len] = 0;
    return len;
}

#pragma thumb reset

