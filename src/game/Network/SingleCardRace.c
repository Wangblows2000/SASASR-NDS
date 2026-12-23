#include <nitro/types.h>
#include "game/Network/SingleCardRace.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"

typedef struct UnkStruct_020186a8 UnkStruct_020186a8;
typedef struct UnkStruct_02020020 UnkStruct_02020020;

struct UnkStruct_020186a8 {
    u8 pad0[0x3c];
    s32 f3c;
    s32 f40;
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    s32 f5c;
    u8 pad60[0x78 - 0x60];
    s32 f78;
    s32 f7c;
    u8 pad80[0x98 - 0x80];
    s32 f98;
    s32 f9c;
    u8 pada0[0xbc - 0xa0];
    s32 fbc;
    s32 fc0;
    u8 padc4[0x101 - 0xc4];
    u8 f101;
    u8 f102;
    u8 f103;
    u8 f104;
};

#pragma thumb on

static inline BOOL check_mode2(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void SingleCardRace_Start(s32 a, s32 b, s32 c, s32 d) {
    UnkStruct_020186a8 *p;
    GameData_ResetRaceSetup((UnkStruct_02015f1c *)(*(u8 * *)&gGameData));
    p = (UnkStruct_020186a8 *)((*(u8 * *)&gGameData) + 0xacc);
    p->f3c = 15;
    p->f40 = 2;
    p->f44 = 3;
    p->fbc = a;
    p->fc0 = b;
    p->f101 = 1;
    p->f103 = 0;
    p->f104 = 1;
    p->f78 = c;
    p->f7c = d;
    if (!check_mode2()) {
        p->f58 = 0;
        p->f5c = 2;
        p->f98 = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c)));
        p->f9c = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c))) == 0;
    } else {
        p->f58 = 2;
        p->f5c = 0;
        p->f98 = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c))) == 0;
        p->f9c = NetSession_GetLocalPlayer(NetManager_GetSession((*(void * *)data_027e018c)));
    }
    RaceResults_Reset((UnkStruct_02020020 *)gRaceResults);
    MainLoop_SetNextState(3);
}

#pragma thumb reset
