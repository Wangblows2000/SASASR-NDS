#include <nitro/types.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetCount(void);

s32 DWCi_GetRequiredSendBufSize(s32 type) {
    s32 n;
    switch (type) {
    case 2:
        return 0x24;
    case 3:
        return 0xc;
    case 4:
        n = DWCi_NodeInfoList_GetCount() - 1;
        if (n == 0) {
            return 0x10;
        }
        return n * 0x18 + 0x10;
    }
    return 8;
}

#pragma thumb reset
