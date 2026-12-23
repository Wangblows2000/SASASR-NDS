#include <nitro/types.h>

extern void *data_027e018c;
extern u8 gUiSceneManager[];
extern char data_021087f8[];
extern char data_0210880c[];
void *NetManager_GetSession(void *);
u16 *NetSession_GetLocalName(void *);
const char *UiSceneManager_GetString(void *, u32, u32);
u32 Text_ExpandUtf8(const char *, u16 *, u32);
void NetSession_Reset(void *);
void NetManager_StartMultibootHost(void *);
void *NetManager_GetMultibootParent(void *);
u32 WM_GetNextTgid(void);
void MultibootParent_Init(void *, u32, u32, u16 *, u16 *, u16 *, s32);
void *NetManager_GetHostLink(void *);
void WirelessHostLink_RequestSetMpFrequency(void *, s32);

#pragma thumb on
void ScriptNet_StartSingleCardHost(void)
{
    u16 title[0x31];
    u16 body[0x60];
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
    NetSession_Reset(NetManager_GetSession(data_027e018c));
    NetManager_StartMultibootHost(data_027e018c);
    w = NetManager_GetMultibootParent(data_027e018c);
    MultibootParent_Init(w, 0x008002d2, WM_GetNextTgid(), &title[1], body, name, n);
    WirelessHostLink_RequestSetMpFrequency(NetManager_GetHostLink(data_027e018c), 0);
}
#pragma thumb reset
