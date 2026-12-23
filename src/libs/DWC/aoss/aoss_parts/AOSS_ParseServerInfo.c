// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct UnkStruct_0211dd74_AOSS_ParseServerInfo UnkStruct_0211dd74_AOSS_ParseServerInfo;

struct UnkStruct_0211dd74_AOSS_ParseServerInfo {
    u8 pad0[0x34];
    u32 f34;
    u32 f38;
};

#pragma thumb on

s32 AOSS_ParseServerInfo(u8 *src, UnkStruct_02076ed4 *out) {
    AossRecord *t;
    s32 n;
    ((void (*)(void *, s32, u32))AOSS_MemSet)(out, 0, sizeof(*out));
    t = (AossRecord *)src;
    for (;;) {
        n = AOSS_NToHs(t->length);
        if (n <= 0) {
            return -1;
        }
        switch (t->type) {
        case 0:
            AOSS_MemCpy((s32)out->f0, (s32)t->data, n);
            break;
        case 1:
            AOSS_MemCpy((s32)out->f80, (s32)t->data, n);
            break;
        case 2:
            AOSS_MemCpy((s32)out->f100, (s32)t->data, n);
            break;
        case 3:
        case 4:
            n = AOSS_NToHs(t->data[0]);
            if (n <= 0) {
                return -2;
            }
            break;
        case 5:
            (*(UnkStruct_0211dd74_AOSS_ParseServerInfo *)&sAossState).f34 = AOSS_NToHl(AOSS_ReadLittleEndian(t->data, n));
            break;
        case 6:
            (*(UnkStruct_0211dd74_AOSS_ParseServerInfo *)&sAossState).f38 = AOSS_NToHl(AOSS_ReadLittleEndian(t->data, n));
            break;
        default:
            return -1;
        }
        if (t->next == 0) {
            break;
        }
        t = (AossRecord *)(src + AOSS_NToHs(t->next));
    }
    return 0;
}

#pragma thumb reset
