#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x16];
    u8 mac[6];
    u16 aid;
} UnkEnt_02040a98;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    UnkEnt_02040a98 ents[1];
} UnkStruct_02040a98;

typedef struct {
    u16 f0;
    u8 pad2[8];
    u8 macA;
    u8 macB;
    u8 macC;
    u8 macD;
    u8 macE;
    u8 macF;
} UnkArg_02040a98;

typedef struct {
    UnkStruct_02040a98 base;
    u8 pad[0x2c - 0xe - sizeof(UnkEnt_02040a98)];
} UnkDummy_02040a98;

#define P_F2C(p) (*(void **)((u8 *)(p) + 0x2c))
#define P_F30(p) (*(void **)((u8 *)(p) + 0x30))
#define P_F34(p) (*(void **)((u8 *)(p) + 0x34))

u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_02040d84(UnkStruct_02040a98 *p, u32 aid);
void func_020d4244(void);
void func_020d4270(u16 aid);
s32 func_020d1334(u16 aid, s32 mode);
void *func_020d12ac(u16 aid);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020d86f4(void);
void func_020380d0(s32 a, void *p);
void func_020436c4(void *a, void *b);

static inline void ClearAll_02040a98(UnkStruct_02040a98 *p, s32 nb) {
    u16 m = nb;
    u32 e = func_020d83fc();
    p->f2 &= m;
    p->f4 &= m;
    p->f6 &= m;
    p->f8 &= m;
    p->fa &= m;
    p->fc &= m;
    func_020d8410(e);
}

static inline void Free_02040a98(void **q) {
    if (*q != NULL) {
        func_020380d0(3, *q);
        *q = NULL;
    }
}

void func_02040a98(UnkStruct_02040a98 *p, u16 aid, u32 event, UnkArg_02040a98 *arg) {
    switch (event) {
    case 2:
        if (p->f0 == 2) {
            u32 e = func_020d83fc();
            p->f2 |= (u16)(1 << aid);
            func_020d8410(e);
            p->ents[aid - 1].mac[0] = arg->macA;
            p->ents[aid - 1].mac[1] = arg->macB;
            p->ents[aid - 1].mac[2] = arg->macC;
            p->ents[aid - 1].mac[3] = arg->macD;
            p->ents[aid - 1].mac[4] = arg->macE;
            p->ents[aid - 1].mac[5] = arg->macF;
            p->ents[aid - 1].aid = aid;
        }
        break;
    case 3:
        if (func_02040d84(p, aid) == 6) {
            break;
        }
        ClearAll_02040a98(p, ~(1 << aid));
        if (p->f0 == 4 && p->f2 == p->fc) {
            func_020d4244();
        }
        break;
    case 10:
        if (p->f0 != 2) {
            if (func_020d1334(aid, 0) == 0) {
                ClearAll_02040a98(p, ~(1 << aid));
                func_020d4270(aid);
            } else {
                u32 e = func_020d83fc();
                s32 m = ~(1 << aid);
                p->f4 &= (u16)m;
                p->f2 &= (u16)m;
                func_020d8410(e);
            }
        } else {
            s32 bit = 1 << aid;
            void *s;
            p->f4 |= (u16)bit;
            if (func_020d1334(aid, 1) == 0) {
                ClearAll_02040a98(p, ~bit);
                func_020d4270(aid);
            }
            s = func_020d12ac(aid);
            if (s != NULL) {
                func_020d5208(s, p->ents[aid - 1].data, 0x16);
            }
        }
        break;
    case 14: {
        s32 nbit;
        s32 bit = 1 << aid;
        nbit = ~bit;
        p->f4 &= (u16)nbit;
        p->f6 |= (u16)bit;
        if (func_020d1334(aid, 2) == 0) {
            ClearAll_02040a98(p, nbit);
            func_020d4270(aid);
        } else {
            u32 e = func_020d83fc();
            p->f6 &= (u16)nbit;
            p->f8 |= (u16)bit;
            func_020d8410(e);
        }
        break;
    }
    case 7: {
        s32 bit = 1 << aid;
        p->f8 &= (u16)~bit;
        p->fa |= (u16)bit;
        break;
    }
    case 9: {
        s32 bit = 1 << aid;
        p->fa &= (u16)~bit;
        p->fc |= (u16)bit;
        if (p->f0 == 4 && p->f2 == p->fc) {
            func_020d4244();
        }
        break;
    }
    case 12:
        p->f0 = (p->f0 == 4) ? 5 : 0;
        if (P_F30(p) != NULL) {
            Free_02040a98(&P_F30(p));
        }
        if (P_F2C(p) != NULL) {
            func_020436c4(P_F34(p), P_F2C(p));
            P_F2C(p) = NULL;
        }
        break;
    case 13:
        switch (arg->f0) {
        case 1:
        case 2:
        case 9:
            p->f0 = 7;
            break;
        case 8:
            break;
        }
        break;
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
        break;
    default:
        func_020d86f4();
        break;
    }
}

#pragma thumb reset
