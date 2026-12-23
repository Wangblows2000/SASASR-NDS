#include <nitro/types.h>

typedef struct {
    u8 pad0[0x14];
    u8 f14[4];
} UnkArg_02051538;

extern void *data_027e018c;
extern u8 gUiSceneManager[];
extern char data_021087f8[];
extern char data_0210880c[];
void ScriptVariant_SetInt(void *, s32);
s32 NetManager_GetLinkState(void *);
void *NetManager_GetSession(void *);
u16 *NetSession_GetLocalName(void *);
const char *UiSceneManager_GetString(void *, u32, u32);
u32 Text_ExpandUtf8(const char *, u16 *, u32);
void *NetManager_GetMultibootParent(void *);
u8 *NetManager_GetHostLink(void *);
s32 MultibootParent_GetState(void *);
s32 MultibootParent_GetChildState(void *, s32);
BOOL MultibootParent_Update(void *, u32);
void NetManager_Stop(void *);
void MultibootParent_StartDownloadAll(void *);
u32 WM_GetNextTgid(void);
void MultibootParent_Init(void *, u32, u32, u16 *, u16 *, u16 *, s32);

#pragma thumb on
void ScriptNet_UpdateSingleCardHost(void *unused, UnkArg_02051538 *arg)
{
    u16 title[0x31];
    u16 body[0x60];
    ScriptVariant_SetInt(arg->f14, 1);
    if (NetManager_GetLinkState(data_027e018c) != 10) {
        return;
    }
    if (NetManager_GetMultibootParent(data_027e018c) == 0) {
        return;
    }
    if (MultibootParent_GetState(NetManager_GetMultibootParent(data_027e018c)) == 0) {
        u16 *name = NetSession_GetLocalName(NetManager_GetSession(data_027e018c));
        const char *s;
        s32 n = 0;
        void *w;
        const u16 *p = name;
        while (*p++ != 0)
            n++;
        s = UiSceneManager_GetString(gUiSceneManager, 0xdf93125b, 0x6856a5bb);
        if (s == 0)
            s = data_021087f8;
        Text_ExpandUtf8(s, &title[1], 0x30);
        s = UiSceneManager_GetString(gUiSceneManager, 0xdf93125b, 0x400b988c);
        if (s == 0)
            s = data_0210880c;
        Text_ExpandUtf8(s, body, 0x60);
        w = NetManager_GetMultibootParent(data_027e018c);
        MultibootParent_Init(w, 0x008002d2, WM_GetNextTgid(), &title[1], body, name, n);
    } else {
        u8 *o = NetManager_GetHostLink(data_027e018c);
        if (!MultibootParent_Update(NetManager_GetMultibootParent(data_027e018c), *(u32 *)(o + 0x31b0))) {
            NetManager_Stop(data_027e018c);
            ScriptVariant_SetInt(arg->f14, 0);
        }
        if (MultibootParent_GetState(NetManager_GetMultibootParent(data_027e018c)) == 2) {
            s32 st = MultibootParent_GetChildState(NetManager_GetMultibootParent(data_027e018c), 1);
            if ((u32)(st - 3) <= 2) {
                MultibootParent_StartDownloadAll(NetManager_GetMultibootParent(data_027e018c));
            }
        }
    }
}
#pragma thumb reset
