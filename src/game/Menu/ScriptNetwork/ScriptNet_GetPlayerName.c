#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    char *f8;
} UnkOut_02050260;

typedef struct {
    UnkOut_02050260 *f0;
    u32 f4;
} UnkArgs_02050260;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_02050260 *fc;
} UnkReq_02050260;

extern void *data_027e018c;
extern char data_021087f0[];
void *NetManager_GetSession(void *);
BOOL NetSession_IsPlayerActive(void *, u32);
u16 *NetSession_GetPlayerName(void *, u32);
char *Text_NarrowUtf16(u16 *);
void MI_CpuCopy8(const void *, void *, u32);
char *OS_SPrintf(char *, const char *);

#pragma thumb on
void ScriptNet_GetPlayerName(void *unused, UnkReq_02050260 *o)
{
    UnkOut_02050260 *out = o->fc->f0;
    if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), (*(UnkArgs_02050260 **)((u8 *)o + 0xc))->f4)) {
        u16 *name = NetSession_GetPlayerName(NetManager_GetSession(data_027e018c), (*(UnkArgs_02050260 **)((u8 *)o + 0xc))->f4);
        if (*name != 0) {
            MI_CpuCopy8(Text_NarrowUtf16(name), out->f8, 0xc);
            return;
        }
        OS_SPrintf(out->f8, data_021087f0);
        return;
    }
    OS_SPrintf(out->f8, data_021087f0);
}
#pragma thumb reset
