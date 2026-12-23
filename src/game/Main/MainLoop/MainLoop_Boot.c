#include <nitro/types.h>
typedef struct { u8 a : 4; u8 b : 4; u8 c : 4; u8 d : 4; } UnkStruct_Nib;
typedef struct {
    u8 pad0[0x5c];
    UnkStruct_Nib n;
    u8 pad5e[0x70 - 0x5e];
} UnkStruct_020166b8_info;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0x10 - 3];
    u32 f10;
} UnkStruct_02114994;
extern UnkStruct_02114994 gMainLoop;
extern void *gDebugMenu;
extern void *gGameData;
extern void *data_027e018c;
void MainLoop_CreateSystems(int);
void DebugMenu_unk_0203c900(void *, int);
void DebugMenu_unk_0203c904(void *, int);
BOOL GameData_CheckSave(void *);
BOOL GameData_LoadLicenses(void *);
void *NetManager_GetClientLink(void *);
void WirelessClientLink_GetFirstHost(void *, u32 *, UnkStruct_020166b8_info *, u32 *, u8 *, u8 *);
void SingleCardRace_Start(int, int, int, int);

static inline BOOL IsMode2(void) {
    return (*(vu16 *)0x02fffc40 == 2) ? TRUE : FALSE;
}

#pragma thumb on
void MainLoop_Boot(void) {
    UnkStruct_020166b8_info info;
    u32 c;
    u32 b;
    u8 d[2];
    if (!IsMode2()) {
        MainLoop_CreateSystems(0);
        DebugMenu_unk_0203c900(gDebugMenu, 1);
        DebugMenu_unk_0203c904(gDebugMenu, 1);
        if (GameData_CheckSave(gGameData)) {
            GameData_LoadLicenses(gGameData);
        }
        gMainLoop.f10 = 2;
        gMainLoop.b2 = 1;
    } else {
        MainLoop_CreateSystems(1);
        void *h = NetManager_GetClientLink(data_027e018c);
        u8 *raw = (u8 *)&info;
        UnkStruct_Nib *n;
        WirelessClientLink_GetFirstHost(h, &b, &info, &c, &d[0], &d[1]);
        n = (UnkStruct_Nib *)(raw + 0x5c);
        SingleCardRace_Start(n->a, n->b, n->c, n->d);
    }
}
#pragma thumb reset
