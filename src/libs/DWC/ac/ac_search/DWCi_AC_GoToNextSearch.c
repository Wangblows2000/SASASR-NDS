#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_020706a4;

BOOL DWCi_AC_BuildSearchList(s32 mode);
u32 DWCi_AC_StartHiddenSearch(u8 *o);
u32 DWCi_AC_RestartSearch(u8 *o);
void DWCi_AC_StartSearch(u32 st);

u32 DWCi_AC_GoToNextSearch(u8 *o, u32 st) {
    switch (st) {
    case 3:
        if (o[0xd12] != 0 || *(u16 *)(o + 0xd16) != 0) {
            if (DWCi_AC_BuildSearchList(1) == 1) {
                st = 4;
                break;
            }
            st = DWCi_AC_StartHiddenSearch(o);
            break;
        }
        if (((UnkBits_020706a4 *)(o + 0xd0b))->hi < 1) {
            st = DWCi_AC_RestartSearch(o);
        } else {
            st = 6;
        }
        break;
    case 4:
        st = DWCi_AC_StartHiddenSearch(o);
        break;
    case 5:
        if (((UnkBits_020706a4 *)(o + 0xd0b))->hi < 1) {
            st = DWCi_AC_RestartSearch(o);
        } else {
            st = 6;
        }
        break;
    }
    DWCi_AC_StartSearch(st);
    return st;
}

#pragma thumb reset
