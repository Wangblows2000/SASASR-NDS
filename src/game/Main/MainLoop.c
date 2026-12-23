#include <nitro/types.h>
#include "game/Main/MainLoop.h"
#include "engine/Core/DebugMenu.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/SingleCardRace.h"
#include "game/Network/WirelessClientLink.h"
#include "game/Race/GameMode.h"
#include "game/Save/GameData.h"

typedef struct UnkStruct_02114994_MainLoop_Boot UnkStruct_02114994_MainLoop_Boot;
typedef struct UnkStruct_02114994_MainLoop_Run UnkStruct_02114994_MainLoop_Run;
typedef struct UnkStruct_Nib UnkStruct_Nib;

struct UnkStruct_Nib { u8 a : 4; u8 b : 4; u8 c : 4; u8 d : 4; };

struct UnkStruct_02114994_MainLoop_Boot {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0x10 - 3];
    u32 f10;
};

struct UnkStruct_02114994_MainLoop_Run {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0xc - 3];
    u32 fc;
    u32 f10;
};

static inline BOOL IsMode2(void) {
    return (*(vu16 *)DSSHARED(0x02fffc40) == 2) ? TRUE : FALSE;
}

#pragma thumb on
void MainLoop_Boot(void) {
    NetGameInfo info;
    u32 c;
    u32 b;
    u8 d[2];
    if (!IsMode2()) {
        MainLoop_CreateSystems(0);
        ((void (*)(void *, int))DebugMenu_unk_0203c900)((void *)gDebugMenu, 1);
        ((void (*)(void *, int))DebugMenu_unk_0203c904)((void *)gDebugMenu, 1);
        if (GameData_CheckSave(gGameData)) {
            GameData_LoadLicenses(gGameData);
        }
        (*(UnkStruct_02114994_MainLoop_Boot *)&gMainLoop).f10 = 2;
        (*(UnkStruct_02114994_MainLoop_Boot *)&gMainLoop).b2 = 1;
    } else {
        MainLoop_CreateSystems((void *)1);
        void *h = (void *)NetManager_GetClientLink((*(void * *)data_027e018c));
        u8 *raw = (u8 *)&info;
        UnkStruct_Nib *n;
        WirelessClientLink_GetFirstHost(h, &b, &info, &c, &d[0], &d[1]);
        n = (UnkStruct_Nib *)(raw + 0x5c);
        SingleCardRace_Start(n->a, n->b, n->c, n->d);
    }
}

void MainLoop_Run(void) {
    for (;;) {
        while ((*(UnkStruct_02114994_MainLoop_Run *)&gMainLoop).b2 != 0) {
            (*(UnkStruct_02114994_MainLoop_Run *)&gMainLoop).b2 = 0;
            MainLoop_LeaveState((*(UnkStruct_02114994_MainLoop_Run *)&gMainLoop).fc);
            (*(UnkStruct_02114994_MainLoop_Run *)&gMainLoop).fc = (*(UnkStruct_02114994_MainLoop_Run *)&gMainLoop).f10;
            MainLoop_EnterState((*(UnkStruct_02114994_MainLoop_Run *)&gMainLoop).fc);
        }
        MainLoop_RunFrame();
    }
}
#pragma thumb reset

