#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x24];
    s32 f24;
    u8 pad28[0x80 - 0x28];
    u32 f80;
    u32 f84;
} UnkWork_020913b4;

typedef struct {
    u32 f0;
    UnkWork_020913b4 *w;
} UnkStruct_02120454;

extern UnkStruct_02120454 sWork_dwc_main;

BOOL DWCi_IsError(void);
void DWCi_InitConnectionList(void);
void DWCi_ChangeState(u32 v);
void DWCi_SetMatchType(u32 v);
s32 DWCi_GetFriendListLen(void);
u32 DWCi_GetMathRand32(u32 max);
void DWCi_ConnectToFriendsAsync(u32 a0, u8 *list, s32 n, u8 c, void *fn, u32 z, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12);
void DWCi_MatchedCallback(void);

BOOL DWC_ConnectToFriendsAsync(u32 a0, u8 *list, s32 n, u8 b, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11, u32 a12) {
    u8 out[0x40];
    u8 order[0x40];
    s32 i;
    s32 k;

    if (DWCi_IsError() || sWork_dwc_main.w->f24 != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    sWork_dwc_main.w->f80 = a4;
    sWork_dwc_main.w->f84 = a5;
    DWCi_ChangeState(4);
    DWCi_SetMatchType(1);
    if (list) {
        DWCi_ConnectToFriendsAsync(a0, list, n, (u8)(b - 1), DWCi_MatchedCallback, 0, a6, a7, a8, a9, a10, a11, a12);
    } else {
        n = 0;
        for (i = 0; i < DWCi_GetFriendListLen(); i++) {
            order[i] = i;
        }
        for (i = 0; i < DWCi_GetFriendListLen(); i++) {
            k = DWCi_GetMathRand32(DWCi_GetFriendListLen() - i);
            out[i] = order[k];
            n++;
            for (; k < DWCi_GetFriendListLen() - i - 1; k++) {
                order[k] = order[k + 1];
            }
        }
        DWCi_ConnectToFriendsAsync(a0, out, n, (u8)(b - 1), DWCi_MatchedCallback, 0, a6, a7, a8, a9, a10, a11, a12);
    }
    return TRUE;
}

#pragma thumb reset
