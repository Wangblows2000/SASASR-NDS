/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210903c[];
s32 VMRefString_Create();
s32 ScriptVariant_SetRefString();
extern u8 kScriptNil[];
s32 ScriptVariant_Assign();

void Script_unk_0205515c(s32 p0, s32 p1) {
    if ((s32)data_0210903c != 0) {
        s32 t0 = VMRefString_Create(data_0210903c);
        ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t0);
        return;
    }
    ScriptVariant_Assign(((u8 *)p1 + 0x14), kScriptNil);
}

#pragma thumb reset
