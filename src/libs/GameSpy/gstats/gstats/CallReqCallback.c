#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 type;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    void *cb;
} Ent_020ac7c8;

typedef struct {
    u8 pad0[0x14];
    void *list;
} State_020ac7c8;

extern State_020ac7c8 sState_gstats;

s32 ArrayLength(void *q);
void *ArrayNth(void *q, s32 idx);
void ArrayDeleteAt(void *q, s32 idx);

typedef void (*Cb0_020ac7c8)(s32, s32, s32, s32, s32);
typedef void (*Cb1_020ac7c8)(s32, s32, s32, s32, s32, s32, s32, s32, s32);
typedef void (*Cb2_020ac7c8)(s32, s32, s32, s32, s32, s32, s32);
typedef void (*Cb3_020ac7c8)(s32, s32, s32, s32);

void CallReqCallback(s32 idx, s32 a, s32 b, s32 c, s32 e) {
    Ent_020ac7c8 *ent;
    void *cb;
    if (idx < 0 || idx >= ArrayLength(sState_gstats.list)) {
        return;
    }
    ent = ArrayNth(sState_gstats.list, idx);
    cb = ent->cb;
    if (cb != 0) {
        switch (ent->type) {
        case 0:
            ((Cb0_020ac7c8)cb)(ent->f4, ent->f8, a, c, ent->f14);
            break;
        case 1:
            ((Cb1_020ac7c8)cb)(ent->f4, ent->f8, ent->fc, ent->f10, a, b, c, e, ent->f14);
            break;
        case 2:
            ((Cb2_020ac7c8)cb)(ent->f4, ent->f8, ent->fc, ent->f10, a, b, ent->f14);
            break;
        case 3:
            ((Cb3_020ac7c8)cb)(ent->f4, ent->f8, a, ent->f14);
            break;
        }
    }
    ArrayDeleteAt(sState_gstats.list, idx);
}

#pragma thumb reset
