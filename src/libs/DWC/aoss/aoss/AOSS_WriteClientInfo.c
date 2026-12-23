// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    s8 type;
    u8 f1;
    u16 len;
    u16 next;
    u8 data[1];
} UnkStruct_020775f0_tlv;

typedef struct {
    u8 pad0[0x24];
    void *f24;
    u32 f28;
} UnkStruct_0211dd74;

typedef struct {
    u8 pad0[0x1d];
    s8 f1d;
} UnkStruct_0211dd94;

extern UnkStruct_0211dd74 sAossState;
extern UnkStruct_0211dd94 data_0211dd94;

u32 AOSS_HToNl(u32 v);

s16 AOSS_WriteClientInfo(u8 *out) {
    UnkStruct_020775f0_tlv *t = (UnkStruct_020775f0_tlv *)out;
    s16 total = 0;
    s16 n;
    s16 m;
    u32 v;
    t->type = data_0211dd94.f1d;
    t->f1 = 1;
    n = sAossState.f28;
    AOSS_MemCpy(t->data, sAossState.f24, n);
    t->len = AOSS_HToNs(n);
    m = ((s16)(n + 6) + 1) / 2 * 2;
    t->next = AOSS_HToNs(m);
    total += m;
    t = (UnkStruct_020775f0_tlv *)(out + m);
    t->type = 0x60;
    t->f1 = 0;
    t->next = AOSS_HToNs(0);
    v = AOSS_HToNl(0xe);
    AOSS_MemCpy(t->data, &v, 4);
    t->len = AOSS_HToNs(4);
    total += 10;
    return total;
}

#pragma thumb reset
