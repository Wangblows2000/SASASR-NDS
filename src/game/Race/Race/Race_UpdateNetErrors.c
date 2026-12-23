#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[4]; u8 b4; u8 b5; u8 pad6[0x10 - 6]; u8 b10; } UnkSnd_020314a8;
typedef struct {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[4];
    UnkSnd_020314a8 *f54;
    u8 pad58[0x78d - 0x58];
    u8 b78d;
    u8 b78e;
    u8 pad78f[0x7b0 - 0x78f];
    s32 f7b0;
    u32 f7b4;
} UnkObj_020314a8;
typedef struct { u8 pad[0x10]; u8 b10; } UnkG_021151c4;
extern void *data_027e018c;
extern u32 kPlayerDisconnectedTexts[];
extern u8 *gRenderList;
extern u8 *data_027e0060;
extern UnkG_021151c4 *gScreenFade;
s32 NetStatus_GetFlags(void);
BOOL Hud_ShowStatusMessage(void *, u32, u32);
void Hud_NotifyMessage(void *, s32);
void NetStatus_SetErrorText(u32);
s32 NetStatus_IsConnectionLostError(void);
s32 NetStatus_HasRecentDisconnect(s32);
s32 NetStatus_GetLeftPlayer(void);
BOOL Hud_HideStatusMessage(void *);
void NetErrorScreen_Show(s32);
void NetErrorMenu_Open(UnkSnd_020314a8 *);
void NetErrorMenu_Update(UnkSnd_020314a8 *);
void OS_ResetSystem(s32);
s32 NetManager_GetLinkType(void *);

static inline BOOL Try_020314a8(UnkObj_020314a8 *o, s32 lvl, u32 a, u32 b) {
    if (o->f7b0 < lvl && Hud_ShowStatusMessage(o->f4c, a, b)) {
        Hud_NotifyMessage(o->f4c, 1);
        o->f7b0 = lvl;
        o->f7b4 = *(vu32 *)0x02fffc3c;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsMode2_020314a8(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void Race_UpdateNetErrors(UnkObj_020314a8 *o) {
    s32 res;
    BOOL handled;
    BOOL played;
    handled = FALSE;
    res = 0;
    played = FALSE;
    if (NetStatus_GetFlags() & 0x18) {
        handled = Try_020314a8(o, 5, 0x1959c577, 0x70c2889a);
        if (handled) {
            if (!(NetStatus_GetFlags() & 8)) {
                NetStatus_SetErrorText(0x82e627b1);
            } else {
                res = NetStatus_IsConnectionLostError();
            }
            played = TRUE;
        }
        handled = TRUE;
    } else if (NetStatus_GetFlags() & 1) {
        if (Try_020314a8(o, 4, 0x1959c577, 0x92bbe319)) {
            NetStatus_SetErrorText(NetManager_GetLinkType(data_027e018c) == 3 ? 0xc5769b2e : 0x82e627b1);
            played = TRUE;
        }
        handled = TRUE;
    } else if (NetStatus_GetFlags() & 4) {
        if (Try_020314a8(o, 3, 0x1959c577, 0x944cfd7c)) {
            NetStatus_SetErrorText(NetManager_GetLinkType(data_027e018c) == 3 ? 0xc5769b2e : 0x82e627b1);
            played = TRUE;
        }
        handled = TRUE;
    } else if (NetStatus_HasRecentDisconnect(300)) {
        s32 i = NetStatus_GetLeftPlayer() * 2;
        Try_020314a8(o, 2, kPlayerDisconnectedTexts[i], kPlayerDisconnectedTexts[(u32)(i + 1)]);
    } else {
        if (o->f7b0 == 2 && Hud_HideStatusMessage(o->f4c)) {
            Hud_NotifyMessage(o->f4c, 0);
            o->f7b0 = 0;
            o->f7b4 = 0;
        }
    }
    if (handled) {
        if (IsMode2_020314a8()) {
            NetErrorScreen_Show(0);
            return;
        }
        if (o->f54 != 0) {
            if (o->f54->b5 == 0 || played) {
                o->f54->b10 = res;
                NetErrorMenu_Open(o->f54);
                o->b78e = 1;
                o->b78d = 0;
                gRenderList[0x209c] = 1;
                data_027e0060[0x64c] = 1;
            }
            NetErrorMenu_Update(o->f54);
            if (o->f54->b4) {
                gScreenFade->b10 = 0;
            } else {
                gScreenFade->b10 = 1;
            }
        } else {
            OS_ResetSystem(0);
        }
    }
}
#pragma thumb reset
