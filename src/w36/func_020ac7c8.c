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

extern State_020ac7c8 data_02121050;

s32 func_0209ae5c(void *q);
void *func_0209ae60(void *q, s32 idx);
void func_0209af3c(void *q, s32 idx);

typedef void (*Cb0_020ac7c8)(s32, s32, s32, s32, s32);
typedef void (*Cb1_020ac7c8)(s32, s32, s32, s32, s32, s32, s32, s32, s32);
typedef void (*Cb2_020ac7c8)(s32, s32, s32, s32, s32, s32, s32);
typedef void (*Cb3_020ac7c8)(s32, s32, s32, s32);

void func_020ac7c8(s32 idx, s32 a, s32 b, s32 c, s32 e) {
    Ent_020ac7c8 *ent;
    void *cb;
    if (idx < 0 || idx >= func_0209ae5c(data_02121050.list)) {
        return;
    }
    ent = func_0209ae60(data_02121050.list, idx);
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
    func_0209af3c(data_02121050.list, idx);
}

#pragma thumb reset
