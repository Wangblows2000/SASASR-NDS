// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Racer/PlayerController.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Graphics/RenderList.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkStruct_0201ad64_blk UnkStruct_0201ad64_blk;
typedef struct UnkStruct_02114f18 UnkStruct_02114f18;

struct UnkStruct_0201ad64_blk { s32 w[9]; };

struct UnkStruct_02114f18 { s32 f[17]; };

extern "C" void _ZdlPv(void *p);

#pragma thumb on
#pragma opt_propagation off

GateTuning *PlayerController_ctor(GateTuning *o, u32 a)
{
    void *vt;
    o->groundProbe = a;
    o->timeM10.hash = 0;
    vt = PlayerController_vtable;
    o->timeM5.hash = 0;
    o->timeP15.hash = 0;
    o->timeP10.hash = 0;
    o->timeP5.hash = 0;
    o->timeP2.hash = 0;
    o->height = (fx32)vt;
    return o;
}

#pragma thumb reset
#pragma opt_propagation reset

struct UnkStruct_0201ad64 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    Racer *owner;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    UnkStruct_0201ad64_blk f20;
};

#define PAD_BLOCKED(pad) ((pad == 0 && ((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) || (!((BOOL (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), pad) && pad != 0))
static inline BOOL Held(int pad, s32 i) {
    UnkStruct_02114f18 *p = (UnkStruct_02114f18 *)gPad;
    if (PAD_BLOCKED(pad)) return FALSE;
    return p->f[(i >= 0 && i < 14) ? i : 13] != 0;
}
static inline s32 Count(int pad, s32 i) {
    UnkStruct_02114f18 *p = (UnkStruct_02114f18 *)gPad;
    if (PAD_BLOCKED(pad)) return 0;
    return p->f[(i >= 0 && i < 14) ? i : 13];
}
static inline BOOL HasPos(int pad) {
    UnkStruct_02114f18 *p = (UnkStruct_02114f18 *)gPad;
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

    switch ((*(u8 * *)&gGameData)[0x11d]) {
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

#ifdef PLATFORM_DC
    /* Both players are on this console: no state is sent, only the session moves on. */
    if (NetManager_GetLinkType(*(u8 **)data_027e018c) &&
        NetSession_GetState(NetManager_GetSession(*(u8 **)data_027e018c)) == 0xcb) {
        NetSession_ChangeState(NetManager_GetSession(*(u8 **)data_027e018c), 0xcc);
    }
#else
    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
        if (NetSession_GetState(NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) != 0xcc && ((u8 *)self->owner)[0xacc] == 0) {
            Racer *o;
            NetSession_SetState(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcc);
            o = self->owner;
            self->f8 = o->base.pos.x;
            self->fc = o->base.pos.y;
            self->f10 = o->base.pos.z;
            self->f14 = 0;
            self->f18 = 0;
            self->f1c = 0;
            self->f20 = *(UnkStruct_0201ad64_blk *)o->base.rot.a;
        } else {
            self->v3();
        }
    }
#endif

    if (p1 == 0 && *(s32 *)((*(u8 * *)&gRace) + 0x77c) != 1) {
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
        ((void (*)(void *, s32 *, BOOL, BOOL, BOOL, BOOL, BOOL, BOOL, BOOL, BOOL, BOOL))Racer_ApplyInputs)(self->owner, &v, ha, hb, flag, 0, hf30, hf2c, hbc, hd, he);
    }
}

void PlayerController_dtor(void) {
}

s32 PlayerController_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

