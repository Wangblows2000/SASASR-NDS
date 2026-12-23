#include <nitro/types.h>
#include "game/Racer/Racer.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Resource/ParamFile.h"
#include "game/Items/Pickup.h"
#include "game/Main/MainLoop.h"
#include "game/Params/RaceParams.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

/* The section and key names are locals (section first): CW then allocates callee-saved registers as the ROM does. */
#define GETI(fld, key, sec) { \
    const char *sn = sec; \
    const char *kn = key; \
    p->fld = ParamRow_GetFixed(s, kn, 0); \
    if (p->f834 == 0) ((void (*)(void *, void *, const char *, const char *, s32, s32))DebugMenu_AddFixed)((*(void * *)&gDebugMenu), &p->fld, kn, sn, 1, 0); \
}
#define GETS(fld, key, sec) { \
    const char *sn = sec; \
    const char *kn = key; \
    p->fld = (s32)ParamRow_GetInt(s, kn, 0); \
    if (p->f834 == 0) ((void (*)(void *, void *, const char *, const char *, s32, s32))DebugMenu_AddInt)((*(void * *)&gDebugMenu), &p->fld, kn, sn, 1, 0); \
}

void Racer_LoadStats(UnkStruct_02027664 *p) {
    char bufA[16];
    char bufB[16];
    char bufC[16];
    char bufD[16];
    char bufE[16];
    void *root;
    void *sec0;
    void *sec1;
    void *s;

    root = (void *)RaceParams_GetRacerRoot((s32)gRaceParams);
    sec0 = ParamFile_FindTable(root, data_021064c4);
    sec1 = ParamFile_FindTable(root, data_021064cc);

    OS_SPrintf(bufA, data_021064c0, ParamRow_GetInt(ParamTable_FindRow(sec1, data_021064d8), kCharacters[p->f83c].folder, 0));
    s = ParamTable_FindRow(sec0, bufA);
    GETI(f6a8, data_021064e0, data_021064d8)
    GETI(f6c0, data_021064ec, data_021064d8)
    GETI(f70c, data_02106500, data_021064d8)
    p->f70c = 0x2000;

    OS_SPrintf(bufB, data_021064c0, ParamRow_GetInt(ParamTable_FindRow(sec1, data_02106518), kCharacters[p->f83c].folder, 0));
    s = ParamTable_FindRow(sec0, bufB);
    GETI(f6ac, data_02106528, data_02106518)
    GETI(f6c4, data_02106538, data_02106518)
    p->f6ac *= 14;

    OS_SPrintf(bufC, data_021064c0, ParamRow_GetInt(ParamTable_FindRow(sec1, data_02106550), kCharacters[p->f83c].folder, 0));
    s = ParamTable_FindRow(sec0, bufC);
    GETI(f6b8, data_02106558, data_02106550)
    GETI(f6bc, data_02106564, data_02106550)
    GETI(f6b0, data_02106578, data_02106550)
    GETI(f6b4, data_0210658c, data_02106550)
    GETS(f720, data_021065a8, data_02106550)
    GETS(f724, data_021065b8, data_02106550)
    GETS(f728, data_021065c8, data_02106550)
    GETS(f72c, data_021065d8, data_02106550)
    p->f6bc *= 5;
    p->f6b4 *= 5;

    OS_SPrintf(bufD, data_021064c0, ParamRow_GetInt(ParamTable_FindRow(sec1, data_021065e4), kCharacters[p->f83c].folder, 0));
    s = ParamTable_FindRow(sec0, bufD);
    GETI(f718, data_021065ec, data_021065e4)
    GETI(f6c8, data_021065f4, data_021065e4)
    GETI(f6cc, data_02106604, data_021065e4)
    GETI(f71c, data_02106614, data_021065e4)

    OS_SPrintf(bufE, data_021064c0, ParamRow_GetInt(ParamTable_FindRow(sec1, data_0210662c), kCharacters[p->f83c].folder, 0));
    s = ParamTable_FindRow(sec0, bufE);
    GETI(f6d0, data_02106638, data_0210662c)
    GETI(f6d4, data_02106644, data_0210662c)
    p->f6d8 = FX_Mul(p->f6d0, ((fx32 *)&data_02105d50)[13]);
    p->f6dc = FX_Mul(p->f6d4, ((fx32 *)&data_02105ed0)[10]);
    GETI(f6e0, data_02106650, data_0210662c)
    GETI(f6e4, data_02106660, data_0210662c)
    GETI(f6ec, data_02106674, data_0210662c)
    GETI(f6e8, data_02106684, data_0210662c)
    GETI(f6f0, data_02106698, data_0210662c)
    GETI(f6f4, data_021066a8, data_0210662c)
    GETI(f6f8, data_021066b8, data_0210662c)
    GETI(f6fc, data_021066c8, data_0210662c)
    GETI(f700, data_021066d8, data_0210662c)
    GETI(f704, data_021066f8, data_0210662c)
    GETI(f708, data_02106704, data_0210662c)
    GETI(f710, data_02106714, data_0210662c)
    GETI(f714, data_02106720, data_0210662c)

    p->f6f4 = 0x733;
    p->f708 = 2;
    if (p->f834 == 1) {
        switch (*(s32 *)(p->f6a0 + 0x88)) {
        case 0:
            p->f6f0 = 0xc00;
            break;
        case 1:
            p->f6f0 = 0x8cd;
            break;
        case 2:
        default:
            p->f6f0 = 0x733;
            break;
        }
    } else {
        p->f6f0 = 0xe66;
    }
    if (p->f838 != 1) {
        p->f748 = 3;
    } else {
        p->f748 = 1;
    }
}

#pragma thumb reset
