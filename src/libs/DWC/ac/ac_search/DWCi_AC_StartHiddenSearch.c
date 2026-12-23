#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_020707f4;

BOOL DWCi_AC_BuildSearchList(s32 mode);
s8 DWCi_AC_GetHiddenChannel(void);
u32 DWCi_AC_GoToNextSearch(u8 *o, u32 st);
u32 DWCi_AC_RestartSearch(u8 *o);

u32 DWCi_AC_StartHiddenSearch(u8 *o) {
    if (*(u16 *)(o + 0xd16) != 0 && DWCi_AC_BuildSearchList(2) == 1) {
        o[0xd11] = DWCi_AC_GetHiddenChannel();
        if ((s8)o[0xd11] < 0) {
            o[0xd15] = 0;
            return DWCi_AC_GoToNextSearch(o, 5);
        }
        return 5;
    }
    if (((UnkBits_020707f4 *)(o + 0xd0b))->hi < 1) {
        return DWCi_AC_RestartSearch(o);
    }
    return 6;
}

#pragma thumb reset
