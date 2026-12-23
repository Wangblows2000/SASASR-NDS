#include <nitro/types.h>
#include "game/Network/NetSession.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_02042778_sub UnkStruct_02042778_sub;
typedef struct UnkStruct_020427c0_sub UnkStruct_020427c0_sub;
typedef struct UnkStruct_02042958_sub UnkStruct_02042958_sub;
typedef struct UnkStruct_02042994_sub UnkStruct_02042994_sub;

struct UnkStruct_02042958_sub {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
};

struct UnkStruct_02042778_sub {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
};

struct UnkStruct_020427c0_sub {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
};

struct UnkStruct_02042994_sub {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
};

#pragma thumb on

void NetSession_DelaySend(s32 p0, s32 p1) {
    if ((u32)(s32)p1 > (u32)*(u32 *)((u8 *)p0 + 0x43c)) {
        *(u32 *)((u8 *)p0 + 0x43c) = p1;
    }
}

void NetSession_SetPlayerDataCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 3)) + 0x110) = p2;
    *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 3)) + 0x114) = p3;
}

void NetSession_ReplacePlayerDataCallback(UnkStruct_02042734 *o, u32 key, u32 nkey, u32 val)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        u32 k = o->tab[i].key;
        if (k == key) {
            o->tab[i].key = nkey;
            o->tab[i].val = val;
        }
    }
}

void NetSession_SetMessageCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x130) = p1;
    *(u32 *)((u8 *)p0 + 0x134) = p2;
}

void NetSession_SetStateCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x138) = p1;
    *(u32 *)((u8 *)p0 + 0x13c) = p2;
}

static inline BOOL isActive(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_02042778_sub **)(o + 8))[idx]->c1;
}

s32 NetSession_GetAverageRoundTrip(u8 *o)
{
    s32 sum = 0;
    s32 n = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (isActive(o, i)) {
            n++;
            sum += *(s32 *)(o + 0x2d8 + i * 0x50);
        }
    }
    if (n != 0) {
        return sum / n;
    }
    return 0;
}

static inline BOOL isActive_NetSession_GetMaxRoundTrip(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_020427c0_sub **)(o + 8))[idx]->c1;
}

s32 NetSession_GetMaxRoundTrip(u8 *o)
{
    s32 max = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (isActive_NetSession_GetMaxRoundTrip(o, i)) {
            s32 v = *(s32 *)(o + 0x2d8 + i * 0x50);
            if (v > max) {
                max = v;
            }
        }
    }
    return max;
}

s32 NetSession_GetStartMargin(void)
{
    switch (NetManager_GetLinkType((u8 *)(*(u32 *)data_027e018c))) {
    case 2:
        return 2;
    case 1:
        return 2;
    case 3:
    default:
        return 100;
    }
}

void NetSession_SetStartTime(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x408) = p1;
}

s32 NetSession_GetStartTime(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x408);
}

void NetSession_ClearTimedMessage(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x40c) = 0;
    *(u32 *)((u8 *)p0 + 0x410) = 0;
}

void NetSession_OnTimedMessage(u8 *o, u8 *m)
{
    u8 idx = m[5];
    u8 b = m[6];
    u32 v;
    u32 t;
    MI_CpuCopy8(m + 7, &v, 4);
    t = v;
    v = t - *(u32 *)(((u8 * (*)(u32))NetManager_GetSession)((*(u32 *)data_027e018c)) + idx * 0x50 + 0x198);
    *(vu32 *)DSSHARED(0x02fffc3c);
    if (*(u32 *)(((u8 * (*)(u32))NetManager_GetSession)((*(u32 *)data_027e018c)) + 0x408) == 0 ||
        v > *(u32 *)(((u8 * (*)(u32))NetManager_GetSession)((*(u32 *)data_027e018c)) + 0x408)) {
        *(u32 *)(o + 0x40c) = v;
        *(u32 *)(o + 0x410) = b;
        *(u32 *)(o + 0x414) = idx;
    }
}

s32 NetSession_ToLocalTime(s32 p0, s32 p1, s32 p2) {
    return ((s32)p1 - *(u32 *)((u8 *)((s32)p0 + ((s32)p2 * 0x50)) + 0x198));
}

s32 NetSession_SetState(s32 p0, s32 p1) {
    s32 v0 = (s32)p1;
    s32 v1;
    if (*(u8 *)((u8 *)p0 + 0xd4) != 0) {
        s32 t2 = *(u32 *)((u8 *)((u8 *)p0 + 0x3d8) + (*(u8 *)((u8 *)p0 + 0xd5) << 2));
        *(u32 *)((u8 *)((u8 *)p0 + 0x3d8) + (*(u8 *)((u8 *)p0 + 0xd5) << 2)) = v0;
        *(u32 *)((u8 *)p0 + 0x3e8) = v0;
        *(u8 *)((u8 *)p0 + 0x3ec) = 1;
        v0 = 1;
        v1 = t2;
    } else {
        s32 t3 = *(u32 *)((u8 *)p0 + 0x3e8);
        *(u32 *)((u8 *)p0 + 0x3e8) = v0;
        v1 = t3;
    }
    ((s32 (*)())NetSession_UpdateStatesEqual)(p0, v0);
    return v1;
}

void NetSession_ChangeState(s32 p0, s32 p1) {
    if ((s32)p1 != *(u32 *)((u8 *)p0 + 0x3e8)) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0xd4);
        s32 v1 = (s32)p1;
        s32 v2 = t0;
        if (t0 != 0) {
            *(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0xd5) << 2)) + 0x3d8) = v1;
            *(u32 *)((u8 *)p0 + 0x3e8) = v1;
            *(u8 *)((u8 *)p0 + 0x3ec) = 1;
            v1 = 0x3ec;
            v2 = 1;
        } else {
            *(u32 *)((u8 *)p0 + 0x3e8) = v1;
        }
        ((s32 (*)())NetSession_UpdateStatesEqual)(p0, v1, v2);
    }
}

s32 NetSession_GetState(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x3e8);
}

s32 NetSession_GetPlayerState(s32 p0, s32 p1) {
    return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x3d8);
}

static inline BOOL isActive_NetSession_AreAllInState(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_02042958_sub **)(o + 8))[idx]->c1;
}

BOOL NetSession_AreAllInState(u8 *o, u32 val)
{
    BOOL r = TRUE;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (isActive_NetSession_AreAllInState(o, i) && val != ((u32 *)(o + 0x3d8))[i]) {
            r = FALSE;
            break;
        }
    }
    return r;
}

static inline BOOL isActive_NetSession_UpdateStatesEqual(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_02042994_sub **)(o + 8))[idx]->c1;
}

void NetSession_UpdateStatesEqual(u8 *o)
{
    BOOL first = TRUE;
    u32 v = 0;
    u32 i;
    o[0x3f4] = 1;
    for (i = 0; i < 4; i++) {
        if (isActive_NetSession_UpdateStatesEqual(o, i)) {
            if (first) {
                first = FALSE;
                v = ((u32 *)(o + 0x3d8))[i];
            } else if (v != ((u32 *)(o + 0x3d8))[i]) {
                o[0x3f4] = 0;
                return;
            }
        }
    }
}

#pragma thumb reset

