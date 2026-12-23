#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *x0;
    void *x4;
    u8 x8[0xc];
    u8 x14;
} UnkStruct_02120304;

typedef struct {
    u8 b[4];
} UnkBytes4_020fda38;

extern UnkBytes4_020fda38 data_020fda38;
extern UnkStruct_02120304 *sWork_util_edit_addr;

void DWCUtilConfig_ParseIpAddr(const u8 *str, u8 *ip);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
BOOL DWC_BACKUPlCheckAddress(u8 *ip);

BOOL DWCUtilEditAddr_IsAddressValid(void) {
    UnkBytes4_020fda38 max = data_020fda38;
    s32 mode;
    u8 ip[4];
    UnkStruct_02120304 *p;
    u8 *row;
    s32 i;
    s32 j;
    u8 *s;
    s32 b;
    BOOL ret;
    s32 k;

    p = sWork_util_edit_addr;
    for (i = 0; i < 4; i++) {
        s = p->x8;
        row = &s[i * 3];
        if (*row == ' ') {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (row[j] > max.b[j]) {
                return FALSE;
            }
            if (row[j] < max.b[j]) {
                break;
            }
        }
    }
    DWCUtilConfig_ParseIpAddr(p->x8, ip);
    ret = FALSE;
    DWCUtil_GetSceneArgs(&mode, NULL);
    if (mode == 1) {
        for (k = 0; k < 4; k++) {
            for (b = 0; b < 8; b++) {
                if (ret) {
                    if (ip[k] & (1 << (7 - b))) {
                        return FALSE;
                    }
                } else if (!(ip[k] & (1 << (7 - b)))) {
                    ret = TRUE;
                }
            }
        }
        return TRUE;
    }
    if (DWC_BACKUPlCheckAddress(ip)) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
