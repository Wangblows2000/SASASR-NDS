// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>
#include "game/Network/SignalStrengthIcon.h"
#include "engine/Sprite/Sprite.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;

#pragma thumb on

void SignalStrengthIcon_Draw(UnkStruct_0200e258 *p) {
    s32 v;
    if (((s32 (*)(UnkStruct_0200e258 *))LoadingScreen_IsActive)(p) != 0) {
        return;
    }
#ifdef PLATFORM_DC
    return;     /* a local game has no signal to show */
#endif
    if (NetManager_GetLinkType(*(void **)data_027e018c) != 0) {
        v = NetManager_GetLinkLevel(*(void **)data_027e018c);
        if (p->f10 != NULL) {
            p->f10->vt[6](p->f10, v);
            Sprite_Draw((Obj_0203d2ec *)p->f10);
        }
    }
}

#pragma thumb reset
