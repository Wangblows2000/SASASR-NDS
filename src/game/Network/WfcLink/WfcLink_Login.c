// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkDev_02044524 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void *get(u32 i);
};

typedef struct {
    u8 pad0[0x28];
    UnkDev_02044524 *f28;
} UnkSys_02044524;

typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u16 data[0xc];
    u16 z;
} UnkInfo_02044524;

struct UnkMgr_02044524 {
    virtual void v0();
    u8 pad4[8];
    u32 fc;
    u32 f10;
    u8 pad14[0x31ac - 0x14];
    u8 f31ac;
    u8 f31ad;
    u8 pad31ae;
    u8 f31af;
    u8 pad31b0[3];
    u8 f31b3;
    u8 f31b4;
    u8 pad31b5;
    u8 f31b6;
    u8 f31b7;
    u32 f31b8;
    u8 pad31bc[0x3270 - 0x31bc];
    u32 f3270;
    u32 f3274;
    u32 f3278;
    u8 pad327c[0x3284 - 0x327c];
    u8 f3284[0x18];
    u16 f329c;
    u16 f329e[0x40];
    u8 pad331e[0x3370 - 0x331e];
    UnkSys_02044524 *f3370;
};

extern "C" {
extern u8 data_021081dc;
void DWC_InitFriendsMatch(u32 a, u32 b, void *c, u32 d, u32 e, u32 f, u32 g);
s32 DWC_LoginAsync(void *p, s32 a, void *cb, s32 b);
BOOL WfcLink_PollError(UnkMgr_02044524 *o);
void WfcLink_HandleError(UnkMgr_02044524 *o);
void OS_Sleep(u32 ms);
void DWC_ProcessFriendsMatch(void);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
void DWC_SetOwnStatusData(void *p, u32 n);
void DWC_SetBuddyFriendCallback(void *cb, s32 a);
s32 DWC_GetIngamesnCheckResult(void);
void NetEventQueue_PushSimple(u32 q, s32 v);
s32 DWC_CheckProfanityExAsync(void *pp, s32 a, s32 b, s32 c, void *x, s32 *cnt, s32 d);
BOOL WfcLink_WaitNameCheck(UnkMgr_02044524 *o, s32 flag);
s32 DWC_UpdateServersAsync(s32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g);
s32 DWC_IsValidFriendData(void *p);
s32 DWC_GetFriendStatusData(void *p, UnkInfo_02044524 *info, void *y);
void WfcLink_OnLogin(void);
void WfcLink_OnBuddyFriend(void);
void WfcLink_OnFriendDeleted(void);
void WfcLink_OnServersUpdated(void);
void WfcLink_OnFriendStatus(void);
void WfcLink_Login(UnkMgr_02044524 *o);
}

#pragma thumb on

static inline void Poll_02044524(UnkMgr_02044524 *o)
{
    if (WfcLink_PollError(o)) {
        WfcLink_HandleError(o);
    }
}

void WfcLink_Login(UnkMgr_02044524 *o)
{
    UnkInfo_02044524 info;
    s32 cnt;
    void *ptr;
    u32 y;
    u32 x;
    u32 i;

    o->f10 = 3;
    DWC_InitFriendsMatch(o->f3270, 0x2d72, &data_021081dc, 0, 0, o->f3274, o->f3278);
    o->f31b4 = 1;
    o->f31ac = 0;
    o->f31b7 = 1;
    if (DWC_LoginAsync(o->f3284, 0, WfcLink_OnLogin, 0) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    while (o->f31ac == 0) {
        OS_Sleep(0x10);
        DWC_ProcessFriendsMatch();
        Poll_02044524(o);
        if (o->f31b6 != 0) {
            break;
        }
    }
    if (o->f31b8 != 0) {
        WfcLink_HandleError(o);
        o->f31b7 = 0;
        return;
    }
    if (o->f31b6 != 0) {
        return;
    }
    o->f31b3 = 1;
    o->f329c = 0xffff;
    if (*(volatile u16 *)&o->f329c != 0) {
        o->f329c = 0;
        if (*(volatile u8 *)&o->f31b3 != 0) {
            MIi_CpuCopy16(o->f3284, info.data, 0x18);
            {
                u16 *d = info.data;
                d[0xc] = 0;
                DWC_SetOwnStatusData(d, 0x1a);
            }
        }
    }
    DWC_SetBuddyFriendCallback(WfcLink_OnBuddyFriend, 0);
    if (DWC_GetIngamesnCheckResult() == 2) {
        NetEventQueue_PushSimple(o->fc, 4);
        o->f31b7 = 0;
        return;
    }
    ptr = o->f3284;
    if (DWC_CheckProfanityExAsync(&ptr, 1, 0, 0, &x, &cnt, 0x80) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    if (WfcLink_WaitNameCheck(o, 1) == 0) {
        Poll_02044524(o);
        o->f31b7 = 0;
        return;
    }
    if (cnt > 0) {
        NetEventQueue_PushSimple(o->fc, 4);
        o->f31b7 = 0;
        return;
    }
    o->f31ad = 0;
    o->f31af = 1;
    if (DWC_UpdateServersAsync(0, WfcLink_OnServersUpdated, 0, WfcLink_OnFriendStatus, 0, WfcLink_OnFriendDeleted, 0) == 0) {
        Poll_02044524(o);
        o->f31af = 0;
    } else {
        while (o->f31ad == 0) {
            OS_Sleep(0x10);
            DWC_ProcessFriendsMatch();
            Poll_02044524(o);
            if (o->f31b6 != 0) {
                break;
            }
        }
        o->f31af = 0;
    }
    if (o->f31b8 == 0) {
        o->f10 = 4;
        NetEventQueue_PushSimple(o->fc, 1);
    }
    o->f31b7 = 0;
    for (i = 0; i < 0x40; i++) {
        if (DWC_IsValidFriendData(o->f3370->f28->get(i)) != 0) {
            if (DWC_GetFriendStatusData(o->f3370->f28->get(i), &info, &y) == 6) {
                o->f329e[i] = info.f18;
            } else {
                o->f329e[i] = 0;
            }
        }
    }
}

#pragma thumb reset
