#include <nitro/types.h>
#include "w93/ctx454.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    u32 unk4;
} UnkEnt93_020ad778;

typedef struct {
    u32 unk0;
    u8 pad4[0x12];
    u8 unk16;
} UnkPeer93_020999a4;

extern u32 data_0212047c[];

BOOL func_0209456c(void);
UnkEnt93_020ad778 *func_020ad778(u32 a);
BOOL func_02099a00(u8 id);
void func_0209a784(u8 id);
UnkPeer93_020999a4 *func_0209998c(void);
u32 func_02091b1c(u8 id);
BOOL func_02098eb0(void);
u32 func_02091a04(u8 id);
BOOL func_0209195c(void);
s32 func_020917f4(void);
s32 func_02099778(void);
UnkPeer93_020999a4 *func_020999a4(s32 i);
s32 func_0208fd44(u32 v);
BOOL func_02099df4(void);
void func_02094480(s32 v);
void func_02094464(u32 v);
BOOL func_02094368(s32 err, s32 code, u32 v);
void func_02075758(s32 err, s32 code);
void func_020b0b84(void *p);
s32 func_02099bbc(void);
void func_020996cc(s32 v);
void func_02092300(void);
void func_02091b08(s32 v);
void func_02094008(void);
BOOL func_02099724(void);

#pragma thumb on
void func_02091e90(u32 a0, s32 kind, BOOL flag, u8 idx)
{
    u8 id;
    u32 v = 0;
    s32 code;
    BOOL b18 = FALSE;
    BOOL b14;
    s32 err;
    UnkEnt93_020ad778 *e;
    s32 i;
    UnkPeer93_020999a4 *q;

    if (func_0209456c() != 0) {
        return;
    }
    switch (kind) {
    case 0:
    case 1:
        err = 0;
        code = 0;
        break;
    case 2:
    case 3:
        err = 6;
        code = -7600;
        break;
    case 4:
        err = 9;
        code = -7601;
        break;
    }
    if (err == 0) {
        if (flag == 0) {
            e = func_020ad778(a0);
            if (e == 0) {
                return;
            }
            id = e->b1;
        } else {
            id = idx;
        }
        if (func_02099a00(id)) {
            b14 = TRUE;
        } else {
            b14 = FALSE;
        }
        if (flag == 0) {
            func_0209a784(id);
        }
        if (func_0209998c() != 0 && id == func_0209998c()->unk16) {
            b18 = TRUE;
        }
        v = func_02091b1c(id);
        data_02120454.p->unk36C &= ~(1 << id);
        if (data_02120454.p->unk398 != 0 && b18 != 0 && func_02098eb0() == 0) {
            data_02120454.p->unk394 = 1;
        }
        if (v == 0) {
            v = func_020ad778(func_02091a04(id))->unk4;
        }
        if (flag == 0) {
            data_0212047c[e->b0] = 0;
        }
    }
    if (data_02120454.p->unkB14 == 1 && func_0209195c() != 0) {
        data_02120454.p->unkB14 = 1;
    } else if (data_02120454.p->unk365 == 3 || *(volatile u8 *)&data_02120454.p->unk365 == 2) {
        data_02120454.p->unkB14 = 0;
    } else {
        if (func_020917f4() == 1) {
            data_02120454.p->unkB14 = 1;
        } else {
            data_02120454.p->unkB14 = 0;
        }
    }
    if (func_02098eb0() != 0) {
        data_02120454.p->unkADC = 0;
        for (i = 0; i < func_02099778();) {
            q = func_020999a4(i);
            if (q->unk0 != data_02120454.p->unk9C8 && func_02091a04(q->unk16) == 0) {
                if (data_02120454.p->cb != 0) {
                    data_02120454.p->cb(err, kind == 0, b18, q->unk16, func_0208fd44(q->unk0), data_02120454.p->cbArg);
                }
                func_02091b1c(q->unk16);
            } else {
                data_02120454.p->unkADC |= 1 << func_020999a4(i)->unk16;
                i++;
            }
        }
    }
    if (kind != 0 && func_0209195c() == 1) {
        data_02120454.p->unkAF0 = 0;
        if (func_02099df4() != 0 && data_02120454.p->unk96C == 0x10 && data_02120454.p->unkA28 == 8) {
            data_02120454.p->unkAB8 = 0;
        }
    }
    if (data_02120454.p->unk2D == 0 && data_02120454.p->state == 5 && b14 == 0) {
        if (data_02120454.p->unk364 == 2 && err == 0) {
            func_02094480(-1);
            func_02094464(v);
        }
        return;
    }
    if (func_02094368(err, code, v) != 0) {
        return;
    }
    if (err != 0) {
        func_02075758(err, code - 80000);
        return;
    }
    if (data_02120454.p->unk364 == 2) {
        if (data_02120454.p->unk2D == 0) {
            func_02094480(-1);
        } else if (func_02099778() == 1) {
            func_02094480(1);
        }
    } else if (func_02099778() == 1) {
        func_02094480(1);
    }
    if (data_02120454.p->unk366 == 2) {
        func_020b0b84(data_02120454.p->unk360);
    }
    if (data_02120454.p->cb != 0 && b14 != 0) {
        data_02120454.p->cb(err, kind == 0, b18, id, func_0208fd44(v), data_02120454.p->cbArg);
    }
    if (data_02120454.p->unk2D != 0 || data_02120454.p->unk364 != 2) {
        if (func_02099bbc() == 1) {
            func_020996cc(1);
        }
        if (func_02099778() == 1) {
            if (data_02120454.p->unk2D != 0) {
                func_02092300();
                func_02091b08(3);
                func_02094008();
                data_02120454.p->unk366 = 0;
                return;
            }
            func_020996cc(0xb);
            return;
        }
        if (data_02120454.p->unk364 == 3 && b18 != 0 && func_02099778() >= 1) {
            if (func_02099778() == 1 && func_02099724() != 0) {
                func_020996cc(0xb);
                return;
            }
            func_020996cc(9);
        }
    }
}
#pragma thumb reset
