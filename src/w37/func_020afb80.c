#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[8]; } UnkStruct_020afb80_k;
typedef void (*CbFn_020afb80)(s32, s32, UnkStruct_020afb80_k *, s32);
typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padc[4];
    s32 state;     /* 0x10 */
    u8 pad14[0x24 - 0x14];
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    u8 pad30[0x3c - 0x30];
    CbFn_020afb80 cb;  /* 0x3c */
    s32 cbArg;     /* 0x40 */
    s32 res;       /* 0x44 */
    s32 res2;      /* 0x48 */
    UnkStruct_020afb80_k key;  /* 0x4c */
} UnkStruct_020afb80;

void func_020b0118(s32);
void func_020afa80(UnkStruct_020afb80 *);
s32 func_0209c198(void);

void func_020afb80(UnkStruct_020afb80 *o, s32 res, s32 res2, UnkStruct_020afb80_k *key) {
    o->res = res;
    o->res2 = res2;
    if (key != NULL) {
        o->key = *key;
    }
    if ((u32)(res - 1) <= 1) {
        o->state = 3;
        o->cb(o->res, o->res2, &o->key, o->cbArg);
        func_020b0118(o->unk8);
    } else {
        func_020afa80(o);
        o->state = 5;
        o->unk2c = func_0209c198() + 1000;
        o->unk24 = 0;
        o->unk28 = 5;
    }
}

#pragma thumb reset
