#ifndef GAME_MENU_SCRIPTDEBUG_H
#define GAME_MENU_SCRIPTDEBUG_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkArg_02055060 UnkArg_02055060;
typedef struct UnkStruct_w15arg UnkStruct_w15arg;

struct UnkArg_02055060 {
    u8 pad0[0x14];
    u8 f14[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210902c[];
extern u8 data_0210903c[];

void Script_FormatArgs(const char **args, char *out, s32 size);
void Script_DebugPrint(s32 p0, UnkStruct_w15arg *p1);
void Script_DebugPrintAt(s32 p0, UnkStruct_w15arg *p1);
void Script_DebugPrintAtColour(s32 p0, UnkStruct_w15arg *p1);
void Script_AddVramBlockSize(s32 p0, s32 p1, u8 *p2);
void Script_DebugPrintVramUsage(void *unused, UnkArg_02055060 *arg);
void Script_unk_02055128(s32 p0, UnkStruct_w15arg *p1);
void Script_unk_0205515c(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTDEBUG_H */
