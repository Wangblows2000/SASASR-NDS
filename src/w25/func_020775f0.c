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

extern UnkStruct_0211dd74 data_0211dd74;
extern UnkStruct_0211dd94 data_0211dd94;

u32 func_02077c78(u32 v);

s16 func_020775f0(u8 *out) {
    UnkStruct_020775f0_tlv *t = (UnkStruct_020775f0_tlv *)out;
    s16 total = 0;
    s16 n;
    s16 m;
    u32 v;
    t->type = data_0211dd94.f1d;
    t->f1 = 1;
    n = data_0211dd74.f28;
    func_02077bc4(t->data, data_0211dd74.f24, n);
    t->len = func_02077ca0(n);
    m = ((s16)(n + 6) + 1) / 2 * 2;
    t->next = func_02077ca0(m);
    total += m;
    t = (UnkStruct_020775f0_tlv *)(out + m);
    t->type = 0x60;
    t->f1 = 0;
    t->next = func_02077ca0(0);
    v = func_02077c78(0xe);
    func_02077bc4(t->data, &v, 4);
    t->len = func_02077ca0(4);
    total += 10;
    return total;
}

#pragma thumb reset
