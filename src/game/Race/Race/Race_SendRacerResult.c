#include <nitro/types.h>

typedef struct {
    s32 a, b, c, d, e;
    s32 f, g;
    s32 arr[12];
} UnkCfg_02031f9c;

typedef struct {
    u8 pad0[0x834];
    s32 f834;
    u8 pad838[0xba0 - 0x838];
    s32 fba0;
    u8 fba4;
} UnkRacer_02031f9c;

typedef struct {
    u8 pad0[0x7ac];
    u32 f7ac;
} UnkStruct_02031f9c;

extern void *data_027e018c;

BOOL NetManager_GetLinkType(void *);
void Racer_WriteFinishState(UnkRacer_02031f9c *, UnkCfg_02031f9c *);
void MI_CpuCopy8(const void *, void *, u32);
void NetManager_SendData(void *, void *, s32, s32);
void *NetManager_GetSession(void *);
void NetSession_DelaySend(void *, s32);

#pragma thumb on
void Race_SendRacerResult(UnkStruct_02031f9c *o, UnkRacer_02031f9c *r)
{
    UnkCfg_02031f9c c;
    u8 buf[0x50];
    if (r->fba4 == 0 && r->f834 == 0 && NetManager_GetLinkType(data_027e018c)) {
        Racer_WriteFinishState(r, &c);
        buf[0] = 8;
        buf[1] = r->fba0;
        MI_CpuCopy8(&c, &buf[2], sizeof(c));
        NetManager_SendData(data_027e018c, buf, 0x4e, -1);
        NetSession_DelaySend(NetManager_GetSession(data_027e018c), 10);
        r->fba4 = 1;
        o->f7ac |= 1 << r->fba0;
    }
}
#pragma thumb reset
