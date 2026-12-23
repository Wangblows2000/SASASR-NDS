#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 pad1[0xa];
    u8 fb;
    u8 fc;
    u8 padd[3];
    u32 f10;
    u32 f14;
} UnkEnt_02015db4;

typedef struct {
    u8 pad0[0x10];
    UnkEnt_02015db4 tab[1];
} UnkObj_02015db4;

void GameData_ResetLicenseData(UnkObj_02015db4 *o);

#pragma thumb on

void GameData_InitLicense(UnkObj_02015db4 *o, s32 i)
{
    o->tab[i].f0 = 0;
    o->tab[i].fc = 0;
    o->tab[i].fb = 0;
    o->tab[i].f14 = 0;
    o->tab[i].f10 = 0;
    GameData_ResetLicenseData(o);
}

#pragma thumb reset
