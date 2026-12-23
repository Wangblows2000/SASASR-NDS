// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct UnkStruct_0211dd74_AOSS_WriteClientInfo UnkStruct_0211dd74_AOSS_WriteClientInfo;
typedef struct UnkStruct_0211dd94_AOSS_WriteClientInfo UnkStruct_0211dd94_AOSS_WriteClientInfo;

struct UnkStruct_0211dd74_AOSS_WriteClientInfo {
    u8 pad0[0x24];
    void *f24;
    u32 f28;
};

struct UnkStruct_0211dd94_AOSS_WriteClientInfo {
    u8 pad0[0x1d];
    s8 f1d;
};

#pragma thumb on

s16 AOSS_WriteClientInfo(u8 *out) {
    AossRecord *t = (AossRecord *)out;
    s16 total = 0;
    s16 n;
    s16 m;
    u32 v;
    t->type = (*(UnkStruct_0211dd94_AOSS_WriteClientInfo *)&data_0211dd94).f1d;
    t->unk_1 = 1;
    n = (*(UnkStruct_0211dd74_AOSS_WriteClientInfo *)&sAossState).f28;
    AOSS_MemCpy((s32)t->data, (s32)(*(UnkStruct_0211dd74_AOSS_WriteClientInfo *)&sAossState).f24, n);
    t->length = ((u16 (*)(u16))AOSS_HToNs)(n);
    m = ((s16)(n + 6) + 1) / 2 * 2;
    t->next = ((u16 (*)(u16))AOSS_HToNs)(m);
    total += m;
    t = (AossRecord *)(out + m);
    t->type = 0x60;
    t->unk_1 = 0;
    t->next = ((u16 (*)(u16))AOSS_HToNs)(0);
    v = AOSS_HToNl(0xe);
    AOSS_MemCpy((s32)t->data, (s32)&v, 4);
    t->length = ((u16 (*)(u16))AOSS_HToNs)(4);
    total += 10;
    return total;
}

#pragma thumb reset
