#include <nitro/types.h>

typedef struct {
    u8 pad0[0x798];
    s32 f798;
} UnkStruct_02031e94;

extern void *data_027e018c;

void *NetManager_GetSession(void *);
s32 NetSession_GetMaxRoundTrip(void *);
s32 NetSession_GetStartMargin(void *);
u8 NetSession_GetLocalPlayer(void *);
void NetSession_SetStartTime(void *, s32);
void MI_CpuCopy8(const void *, void *, u32);
void NetManager_SendData(void *, void *, s32, s32);
void NetSession_ChangeState(void *, s32);

#pragma thumb on
void Race_ScheduleNetStart(UnkStruct_02031e94 *o, s32 t)
{
    u8 buf[8];
    if (t <= 0) {
        t = NetSession_GetMaxRoundTrip(NetManager_GetSession(data_027e018c));
        t += NetSession_GetStartMargin(NetManager_GetSession(data_027e018c));
        if (t < 10) {
            t = 10;
        }
        if (t > 240) {
            t = 240;
        }
        t += 180;
    }
    buf[0] = 5;
    buf[1] = NetSession_GetLocalPlayer(NetManager_GetSession(data_027e018c));
    o->f798 = t + *(s32 *)0x02fffc3c;
    NetSession_SetStartTime(NetManager_GetSession(data_027e018c), o->f798);
    MI_CpuCopy8(&o->f798, &buf[2], 4);
    NetManager_SendData(data_027e018c, buf, 6, -1);
    NetSession_ChangeState(NetManager_GetSession(data_027e018c), 0xcb);
}
#pragma thumb reset
