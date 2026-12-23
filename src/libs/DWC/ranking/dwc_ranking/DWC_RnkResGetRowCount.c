#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 size;
    u32 type;
    u32 *data;
} UnkInfo_0208f26c;
BOOL DWCi_IsError(void);
s32 DWCi_RnkGetResponse(UnkInfo_0208f26c *);

s32 DWC_RnkResGetRowCount(u32 *out) {
    UnkInfo_0208f26c info;
    s32 r;
    if (DWCi_IsError()) {
        return 1;
    }
    r = DWCi_RnkGetResponse(&info);
    if (r != 0) {
        return r;
    }
    if (out == 0) {
        return 2;
    }
    switch (info.type) {
    case 0:
        return 0x10;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    *out = *info.data;
    return 0;
}

#pragma thumb reset
