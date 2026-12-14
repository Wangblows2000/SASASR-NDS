#include <nitro/types.h>

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[0x16 - 0xe];
    u8 unk16;
    u8 pad17[1];
    s32 unk18;
    u64 unk1C;
    u8 pad24[0x28 - 0x24];
} UnkEnt_02092eb8;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u8 padC[4];
    u32 unk10;
    u32 unk14;
} UnkGlob_02092eb8;

extern UnkGlob_02092eb8 data_021205fc;
extern struct { u32 unk0; s32 unk4; } data_0210ebdc;

u8 *func_020996c0(void);
s32 func_02075744(void);
void func_020b09c8(u32);
void func_020ad51c(u32);
u64 func_020d7dd8(void);
void func_02093f80(s32, s32);
s32 func_02096634(u32);
s32 func_02099bbc(void);
void func_020996cc(u32);
void func_02096278(u32, u32);
BOOL func_02096258(void);
void func_02099ac8(void);
s32 func_0209492c(u32);
BOOL func_02097da8(s32);
BOOL func_02096874(u32);
void func_02093f64(void);
void func_02094eb8(s32, u32, u32, u16, void *, u32);
BOOL func_02096844(u32);
s32 func_020918f8(void);
BOOL func_02098eb0(void);
UnkEnt_02092eb8 *func_020999a4(s32);
BOOL func_02091a04(u8);
s32 func_02097cd4(u32, u32);
BOOL func_02099724(void);
void func_02098e40(void);
void func_020b0b84(u32);
void func_02097d2c(void);
s32 func_02099778(void);
void func_02091c64(u8);
void func_02098f54(u32);
void func_0209973c(void);
void func_02099d74(void);
void func_02098b0c(s32, u32, u32, void *);
BOOL func_02099d40(void);
UnkEnt_02092eb8 *func_02099978(void);
u64 func_02099b0c(void);
void func_02099d50(void);
void func_020b3204(u32);
void func_020b3094(u32);
BOOL func_020b3240(u32);
void func_02092e8c(u32);
void func_020b0348(void);
void func_020af9b4(void);
BOOL func_02097238(void);
void func_020994c0(void);
void func_02099090(u32);
BOOL func_020975d8(void);
BOOL func_02097a48(void);

#define CTX() func_020996c0()
#define F32(o) (*(u32 *)(CTX() + (o)))
#define S32(o) (*(s32 *)(CTX() + (o)))
#define U8(o) (*(u8 *)(CTX() + (o)))
#define F64(o) (*(u64 *)(CTX() + (o)))
#define MS(t) (((u64)(t) * 64) / 0x82ea)

#pragma thumb on
void func_02092eb8(s32 arg)
{
    u64 now;
    u32 t;
    s32 j;
    UnkEnt_02092eb8 *e;
    s32 i;
    u32 mask;
    u8 id;
    u32 *p;

    if (CTX() == NULL || func_02075744() != 0) {
        return;
    }
    if (arg == 0) {
        if (F32(0x10) != 0) {
            func_020b09c8(F32(0x10));
        }
        if (F32(4) != 0) {
            func_020ad51c(*(u32 *)F32(4));
        }
        return;
    }
    if (F32(0x61c) == 0) {
        return;
    }
    switch (F32(0x61c)) {
    case 3:
        if (F32(0x644) != 0) {
            now = func_020d7dd8();
            if (MS(now - F64(0x648)) > F32(0x644)) {
                F32(0x644) = 0;
                if (F32(0x798) != 0) {
                    CTX();
                    U8(0x62b)++;
                    if (U8(0x62b) > U8(0x7b6)) {
                        func_02093f80(0x15, -80432);
                        return;
                    }
                    func_02096634(0);
                    return;
                }
                if (func_02099bbc() == 1) {
                    func_020996cc(1);
                    break;
                }
                if (U8(0x15) == 3) {
                    CTX();
                    U8(0x62b)++;
                    if (U8(0x62b) > U8(0x7b6)) {
                        func_02093f80(0x15, -80430);
                        return;
                    }
                    func_02096278(F32(0x554), 0);
                    if (func_02096258()) {
                        return;
                    }
                } else if (U8(0x15) == 1) {
                    func_02099ac8();
                    if (func_02096634(0) == 0) {
                        return;
                    }
                } else {
                    func_02099ac8();
                    if (func_02096634(0) == 0) {
                        return;
                    }
                }
            }
        }
        if (F32(0x638) != 0) {
            now = func_020d7dd8();
            if (MS(now - F64(0x63c)) >= 3000) {
                func_02096278(F32(0x554), 0);
                if (func_02096258()) {
                    return;
                }
            }
        }
        break;
    case 2:
    case 4:
    case 0x16:
        if (S32(0x5e4) > 0) {
            if (F32(0x61c) == 2) {
                if (S32(0x5e4) == 1 || F32(0x7ac) <= 1) {
                    t = 4000;
                } else {
                    t = 12000;
                }
            } else if (F32(0x61c) == 0x16) {
                t = 4000;
            } else if (S32(0x5e4) == 1) {
                t = 4000;
            } else {
                t = 12000;
            }
            now = func_020d7dd8();
            if (MS(now - F64(0x5e8)) > t) {
                if (func_02097da8(func_0209492c(F32(0x67c)))) {
                    return;
                }
                S32(0x5e4) = 0;
            }
        }
        break;
    case 6:
        if (F64(0x608) != 0) {
            now = func_020d7dd8();
            if (MS(now - F64(0x608)) > 25000) {
                F64(0x608) = 0;
                if (func_02099bbc() == 1) {
                    func_020996cc(1);
                    break;
                }
                if (func_02096874(F32(0x554)) == 0) {
                    func_02099ac8();
                    return;
                }
            }
        } else if (U8(0x6d8) == 6) {
            now = func_020d7dd8();
            if (MS(now - F64(0x768)) > 6000) {
                if (func_02099bbc() == 1) {
                    func_02093f64();
                    func_020996cc(1);
                    break;
                }
                U8(0x6d9)++;
                if (U8(0x6d9) > 5) {
                    func_02093f64();
                    if (func_02096874(F32(0x554)) == 0) {
                        func_02099ac8();
                        return;
                    }
                } else {
                    func_02094eb8(6, F32(0x760), F32(0x6dc), *(u16 *)(CTX() + 0x6da), CTX() + 0x6e0, F32(0x764));
                    if (func_02096258()) {
                        return;
                    }
                }
            }
        }
        break;
    case 14:
        if (U8(0x6d8) == 2) {
            if ((U8(0x15) == 0 && MS(func_020d7dd8() - F64(0x768)) > 6000) ||
                (U8(0x15) != 0 && MS(func_020d7dd8() - F64(0x768)) > 19000)) {
                func_02093f64();
                if (func_02099bbc() == 1) {
                    func_020996cc(1);
                    break;
                }
                if (func_02096844(F32(0x554)) == 0) {
                    return;
                }
            }
        }
        break;
    case 16:
        if (U8(0x6d8) == 8) {
            now = func_020d7dd8();
            if (MS(now - F64(0x768)) > 30000) {
                U8(0x6d9)++;
                if (U8(0x6d9) != 0) {
                    func_02093f64();
                    if (func_02096844(F32(0x554)) == 0) {
                        return;
                    }
                }
            }
        }
        break;
    case 1:
        if (func_020918f8() == 4 && U8(0x62f) != 0) {
            now = func_020d7dd8();
            if (MS(now - F64(0x670)) > 30000) {
                p = (u32 *)(CTX() + 0x554);
                if (U8(0x62e) >= 5) {
                    if (func_02096874(p[0]) == 0) {
                        return;
                    }
                } else {
                    func_02094eb8(0x40, p[0], p[1], *(u16 *)(p + 3), 0, 0);
                    if (func_02096258()) {
                        return;
                    }
                    U8(0x62e)++;
                    now = func_020d7dd8();
                    F64(0x670) = now - 12567750;
                }
            }
        }
        break;
    case 9:
        func_02099bbc();
        p = (u32 *)CTX();
        *(u32 *)((u8 *)p + 0x788) = 0;
        *((u8 *)p + 0x79c) = 0;
        *((u8 *)p + 0x79d) = 0;
        if (func_02098eb0() == 0 && func_02091a04(func_020999a4(0)->unk16) == 0) {
            func_02093f80(0x15, -80431);
            return;
        }
        *(u32 *)((u8 *)p + 0x788) |= 1 << func_02097cd4(*(u32 *)((u8 *)p + 0x678), 1);
        if (func_02098eb0()) {
            if (func_02099724() == 0) {
                func_02093f80(0x15, -80431);
                break;
            }
            func_02098e40();
            func_020996cc(10);
            func_020b0b84(F32(0x10));
            func_02097d2c();
        } else {
            func_020b0b84(F32(0x10));
            func_020996cc(10);
            func_02097d2c();
        }
        break;
    case 10:
        if (func_02098eb0()) {
            now = func_020d7dd8();
            if (MS(now - F64(0x670)) > 5000) {
                func_02098e40();
                if (++U8(0x79c) > 5) {
                    mask = ~(F32(0x788) & F32(0x78c));
                    for (i = 0; i < func_02099778(); i++) {
                        id = func_020999a4(i)->unk16;
                        if ((1 << id) & mask) {
                            func_02091c64(id);
                        }
                    }
                    F32(0x788) = F32(0x78c);
                }
            }
            if ((F32(0x788) ^ F32(0x78c)) == 0) {
                func_020996cc(0xb);
            }
        } else {
            now = func_020d7dd8();
            if (MS(now - F64(0x670)) > 60000) {
                func_02093f80(0x15, -80431);
            }
        }
        break;
    case 11:
        if (func_02098eb0()) {
            if (func_02099724() == 0) {
                func_02093f80(0x15, -80431);
                break;
            }
            func_02098f54(0);
            F64(0x7a0) = 0;
            func_0209973c();
            func_02099d74();
            func_020b0b84(F32(0x10));
        } else {
            now = func_020d7dd8();
            if (MS(now - F64(0x670)) > 20000) {
                func_020996cc(1);
            }
        }
        break;
    case 12:
        if (S32(0x5e4) > 0) {
            now = func_020d7dd8();
            if (MS(now - F64(0x5e8)) > 8000) {
                if (++U8(0x794) > 15) {
                    func_02093f80(0x15, -80432);
                    break;
                }
                if (func_02097da8(func_0209492c(0))) {
                    return;
                }
                S32(0x5e4) = 0;
            }
        }
        break;
    }

    if (F32(0x61c) == 0xe || F32(0x61c) == 5) {
        if (F64(0x600) != 0) {
            now = func_020d7dd8();
            if (MS(now - F64(0x600)) > 10000) {
                func_02098b0c(1, 0, 0, CTX() + 0x610);
            }
        }
    }
    if (func_02099d40() == 0 && F32(0x5a4) == 0 && F32(0x61c) == 1 && F32(0x57c) == 0 && func_02099778() > 2) {
        for (j = 1; j < func_02099778(); j++) {
            e = func_020999a4(j);
            if (func_02099978() != e && func_02091a04(e->unk16) == 0) {
                if (e->unk1C == 0) {
                    e->unk1C = func_02099b0c();
                }
                if (e->unk1C < func_020d7dd8() && e->unk18 <= data_0210ebdc.unk4) {
                    e->unk1C = func_02099b0c();
                    *(UnkEnt_02092eb8 *)(CTX() + 0x554) = *e;
                    F32(0x5a4) = 1;
                    func_02096278(e->unk0, 0);
                    if (func_02096258()) {
                        F32(0x5a4) = 0;
                        func_02099ac8();
                    } else {
                        func_02099d50();
                        func_020996cc(3);
                    }
                    break;
                }
            }
        }
    }
    if (F32(0x5e0) != 0) {
        data_021205fc.unk14 = 0;
        data_021205fc.unk10 = 0;
        func_020b3204(F32(0x5e0));
        if (data_021205fc.unk10 != 0) {
            func_020b3094(F32(0x5e0));
            F32(0x5e0) = 0;
        }
        if (F32(0x5e0) != 0 && func_020b3240(F32(0x5e0)) != 0 && F64(0x5f0) != 0) {
            now = func_020d7dd8();
            if (F64(0x5f0) < now) {
                func_02093f80(6, -85010);
            }
        }
    }
    func_02092e8c(F32(0x10));
    data_021205fc.unk8 = 0;
    data_021205fc.unk0 = 1;
    func_020b0348();
    data_021205fc.unk0 = 0;
    if (data_021205fc.unk8 == 1) {
        data_021205fc.unk8 = 0;
        func_020af9b4();
    }
    if (F32(4) != 0) {
        func_020ad51c(*(u32 *)F32(4));
    }
    if (F32(0x61c) == 0x15) {
        now = func_020d7dd8();
        if (MS(now - F64(0x668)) > 3000 && func_02097238() != 0) {
            return;
        }
    }
    func_020994c0();
    func_02099090(0);
    if (func_020975d8() && func_02097a48()) {
        return;
    }
}
#pragma thumb reset
