#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct UnkArg_02053538 {
    u8 pad0[0xc];
    char **val;    /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
} UnkArg_02053538;

extern u8 *gGameData;
BOOL DWC_CheckFriendKey(u8 *p, u64 id);

void Script_IsFriendCodeValid(s32 p0, UnkArg_02053538 *p1) {
    s32 i;
    const char *str = p1->val[0];
    u64 total = 0;
    u64 mult = 1;
    s32 pos;
    for (i = 11, pos = 13; i >= 0; i--, pos--) {
        total += mult * (str[pos] - '0');
        mult *= 10;
        if (pos == 10 || pos == 5) pos--;
    }
    if (DWC_CheckFriendKey(gGameData + 0x26c, total)) {
        UnkVar_w15 t;
        t.a = 1;
        t.b = 2;
        ScriptVariant_Assign(p1->f14, &t);
        ScriptVariant_dtor(&t);
    } else {
        UnkVar_w15 f;
        f.a = 0;
        f.b = 2;
        ScriptVariant_Assign(p1->f14, &f);
        ScriptVariant_dtor(&f);
    }
}

#pragma thumb reset
