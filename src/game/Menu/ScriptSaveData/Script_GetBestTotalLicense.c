#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } UnkE_func_020533c0;
typedef struct { u8 pad[0xb8]; UnkE_func_020533c0 tab[0x18]; } UnkG_func_020533c0;
extern UnkG_func_020533c0 *gGameData;
void ScriptVariant_SetInt(void *p, s32 v);

void Script_GetBestTotalLicense(s32 p0, UnkStruct_w15arg *p1) {
    s32 idx = p1->val[0];
    if (idx < 0x18) {
        UnkVar_w15 t;
        t.a = gGameData->tab[idx].b2;
        t.b = 2;
        ScriptVariant_Assign(p1->f14, &t);
        ScriptVariant_dtor(&t);
        return;
    }
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset
