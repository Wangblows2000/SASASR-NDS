// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10[9];
} UnkStruct_0201ad64_owner;

typedef struct { s32 w[9]; } UnkStruct_0201ad64_blk;

struct UnkStruct_0201ad64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    UnkStruct_0201ad64_owner *owner;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    UnkStruct_0201ad64_blk f20;
};

struct UnkStruct_02114f18 { s32 f[17]; };

extern "C" {
extern u8 *gGameData;
extern void *data_027e018c;
extern u8 *gRace;
extern UnkStruct_02114f18 *gPad;
extern void *gDebugMenu;
extern s32 data_021049bc;

BOOL NetManager_GetLinkType(void *p);
void *NetManager_GetSession(void *p);
s32 NetSession_GetState(void *p);
void NetSession_SetState(void *p, s32 v);
BOOL DebugMenu_IsOpen(void *p);
BOOL DebugMenu_IsPadEnabled(void *p, s32 v);
void Racer_ApplyInputs(void *self, s32 *p1, BOOL a2, BOOL a3, BOOL a4, BOOL a5, BOOL a6, BOOL a7, BOOL a8, BOOL a9, BOOL a10);
}

#define PAD_BLOCKED(pad) ((pad == 0 && DebugMenu_IsOpen(gDebugMenu)) || (!DebugMenu_IsPadEnabled(gDebugMenu, pad) && pad != 0))
static inline BOOL Held(int pad, s32 i) {
    UnkStruct_02114f18 *p = gPad;
    if (PAD_BLOCKED(pad)) return FALSE;
    return p->f[(i >= 0 && i < 14) ? i : 13] != 0;
}
static inline s32 Count(int pad, s32 i) {
    UnkStruct_02114f18 *p = gPad;
    if (PAD_BLOCKED(pad)) return 0;
    return p->f[(i >= 0 && i < 14) ? i : 13];
}
static inline BOOL HasPos(int pad) {
    UnkStruct_02114f18 *p = gPad;
    if (PAD_BLOCKED(pad)) return FALSE;
    return p->f[16] >= 0 && p->f[15] >= 0;
}

#pragma thumb on
extern "C" void PlayerController_Update(UnkStruct_0201ad64 *self, s32 p1) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    int dx; /* int, not s32: the type decides its stack slot */
    BOOL ha, hb, hf30, hf2c, hd, flag, he, hbc;

    switch (gGameData[0x11d]) {
    default:
    case 0:
        a = 0; b = 7; c = 1; d = 6; e = 2;
        break;
    case 1:
        a = 1; b = 3; c = 3; d = 6; e = 7;
        break;
    case 2:
        a = 7; b = 6; c = 6; d = 1; e = 3;
        break;
    }

    if (NetManager_GetLinkType(data_027e018c)) {
        if (NetSession_GetState(NetManager_GetSession(data_027e018c)) != 0xcc && ((u8 *)self->owner)[0xacc] == 0) {
            UnkStruct_0201ad64_owner *o;
            NetSession_SetState(NetManager_GetSession(data_027e018c), 0xcc);
            o = self->owner;
            self->f8 = o->f4;
            self->fc = o->f8;
            self->f10 = o->fc;
            self->f14 = 0;
            self->f18 = 0;
            self->f1c = 0;
            self->f20 = *(UnkStruct_0201ad64_blk *)o->f10;
        } else {
            self->v3();
        }
    }

    if (p1 == 0 && *(s32 *)(gRace + 0x77c) != 1) {
        return;
    }

    dx = 0;
    if (Held(0, 9)) {
        dx = -0x1000;
    } else if (Held(0, 10)) {
        dx = 0x1000;
    }
    ha = Held(0, a);
    hb = Held(0, b);
    if (!hb) hb = Held(0, c);
    hf30 = Held(0, 12);
    hf2c = Held(0, 11);
    hd = Held(0, d);
    if (!hd) hd = HasPos(0);
    flag = (data_021049bc != dx);
    if (flag) {
        flag = Held(0, b);
        if (flag) flag = Count(0, b) < 15;
        if (!flag) {
            flag = Held(0, c);
            if (flag) flag = Count(0, c) < 15;
        }
    }
    he = Held(0, e);
    hbc = Held(0, b);
    if (!hbc) hbc = Held(0, c);
    {
        s32 v = dx;
        Racer_ApplyInputs(self->owner, &v, ha, hb, flag, 0, hf30, hf2c, hbc, hd, he);
    }
}
#pragma thumb reset
