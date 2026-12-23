// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Network/MultibootParent.h"
#include "engine/Memory/Heap.h"
#include "game/Network/NetHeap.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mb/mb_common.h"
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkEnt_02040e18 UnkEnt_02040e18;
typedef struct UnkStruct_020ec838 UnkStruct_020ec838;

struct UnkEnt_02040e18 {
    u8 pad0[6];
    u8 mac[6];
    u8 padc[0x12];
};

struct UnkStruct_020ec838 {
    u8 pad0[0x14];
    s32 f14;
};

extern "C" {

#pragma thumb on

MultibootParent *MultibootParent_ctor(MultibootParent *o, s32 heap) {
    o->heap = (NetHeap *)heap;
    {
        MultibootChildMasks zero = {0};
        o->masks = zero;
    }
    MI_CpuFill8(o->children[0].macAddress, 0, 6);
    o->children[0].playerNo = 0;
    o->work = 0;
    o->segment = 0;
    (*(MultibootParent * *)sMultibootParent) = o;
    return o;
}

#pragma thumb reset

}

#pragma thumb on

s32 MultibootParent_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
    if (t0 != 0) {
        NetHeap_Free((u8 *)*(u32 *)((u8 *)p0 + 0x34), t0);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x30);
    if (t1 != 0) {
        if (t1 != 0) {
            Heap_Free((void *)3, (void *)t1);
            *(u32 *)((u8 *)p0 + 0x30) = 0;
        }
    }
    if ((s32)p0 == *(u32 *)sMultibootParent) {
        *(u32 *)sMultibootParent = 0;
    }
    return (s32)p0;
}

void MultibootParent_Init(MultibootParent *o, u32 a1, u16 a2, const u16 *s1, const u16 *s2, const u16 *nick, u32 nickLen)
{
    OSOwnerInfo owner;
    MBUserInfo user;
    s32 i;

    o->tgid = a2;
    for (i = 0; i < 0x30; i++) {
        if ((sMultibootTitle[i] = s1[i]) == 0) {
            break;
        }
    }
    sMultibootTitle[0x30] = 0;
    for (i = 0; i < 0x60; i++) {
        if ((sMultibootIntroduction[i] = s2[i]) == 0) {
            break;
        }
    }
    sMultibootIntroduction[0x60] = 0;
    OS_GetOwnerInfo(&owner);
    user.favoriteColor = owner.favoriteColor;
    if (nick != NULL && nickLen != 0) {
        user.nameLength = nickLen;
        MI_CpuCopy8(nick, user.name, nickLen * 2);
    } else {
        user.nameLength = owner.nickNameLength;
        MI_CpuCopy8(owner.nickName, user.name, owner.nickNameLength * 2);
    }
    user.playerNo = 0;
    o->work = (void *)NetHeap_Alloc((u8 *)o->heap, 0xb100, 0x3d);
    if (MB_Init((void *)(u32)o->work, &user, a1, a2, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, 1);
    MB_CommSetParentStateCallback((s32)MultibootParent_ParentStateCallback);
    o->masks.state = 1;
}

void MultibootParent_ParentStateCallback(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)(...))MultibootParent_OnParentState)(*(u32 *)sMultibootParent, p0, p1, p2);
}

BOOL MultibootParent_RegisterFile(MultibootParent *p, UnkArg_020408e8 *a) {
    FSFile file;
    FSFile *fp;
    BOOL ok = FALSE;
    if (a->f0 == 0) {
        fp = (FSFile *)NULL;
    } else {
        fp = &file;
        FS_InitFile((UnkStruct_020cb280 *)fp);
        if (!((BOOL (*)(FSFile *, u32))FS_OpenFile)(fp, a->f0)) {
            return ok;
        }
    }
    if (MB_GetSegmentLength(fp)) {
        u32 size;
        Heap_Push(2);
        size = 0x10000;
        p->segment = Heap_Alloc(3, size);
        Heap_Pop();
        if (p->segment != NULL) {
            if (MB_ReadSegment(fp, (u8 *)p->segment, size) && MB_RegisterFile((u8 *)a, (u8 *)p->segment)) {
                ok = TRUE;
            }
            if (!ok && p->segment != NULL) {
                Heap_Free((void *)3, p->segment);
                p->segment = NULL;
            }
        }
    }
    if (fp == &file) {
        FS_CloseFile((s32)&file);
    }
    return ok;
}

void MultibootParent_KickChild(MultibootParent *p, u32 ch) {
    u32 e;
    if (MB_CommResponseRequest(ch, 0) == 0) {
        u16 m = ~(1 << ch);
        e = OS_DisableInterrupts();
        p->masks.connected &= m;
        p->masks.requested &= m;
        p->masks.entry &= m;
        p->masks.downloading &= m;
        p->masks.bootable &= m;
        p->masks.rebooting &= m;
        OS_RestoreInterrupts(e);
        MB_DisconnectChild(ch);
    } else {
        e = OS_DisableInterrupts();
        p->masks.requested &= (u16)~(1 << ch);
        p->masks.connected &= (u16)~(1 << ch);
        OS_RestoreInterrupts(e);
    }
}

void MultibootParent_StartDownloadAll(MultibootParent *p) {
    u16 ch;
    p->masks.state = 3;
    for (ch = 1; ch < 16; ch++) {
        u32 bit = 1 << ch;
        if ((p->masks.connected & bit) && MultibootParent_GetChildState((UnkStruct_02040d84 *)p, ch) == 1) {
            u16 m = ~bit;
            u32 e = OS_DisableInterrupts();
            p->masks.connected &= m;
            p->masks.requested &= m;
            p->masks.entry &= m;
            p->masks.downloading &= m;
            p->masks.bootable &= m;
            p->masks.rebooting &= m;
            OS_RestoreInterrupts(e);
            MB_DisconnectChild(ch);
        }
    }
}

void MultibootParent_Cancel(u8 *p0) {
    s32 t0 = *(u16 *)p0;
    if (t0 != 6) {
        if (t0 != 0) {
            if (t0 == 5) {
                *(u16 *)p0 = 0;
                return;
            }
            *(u16 *)p0 = 6;
            ((s32 (*)(...))MB_EndToIdle)(p0, 6);
        }
    }
}

#define P_F2C(p) (*(void **)((u8 *)(p) + 0x2c))
#define P_F30(p) (*(void **)((u8 *)(p) + 0x30))
#define P_F34(p) (*(void **)((u8 *)(p) + 0x34))

static inline void ClearAll_02040a98(MultibootParent *p, s32 nb) {
    u16 m = nb;
    u32 e = OS_DisableInterrupts();
    p->masks.connected &= m;
    p->masks.requested &= m;
    p->masks.entry &= m;
    p->masks.downloading &= m;
    p->masks.bootable &= m;
    p->masks.rebooting &= m;
    OS_RestoreInterrupts(e);
}

static inline void Free_02040a98(void **q) {
    if (*q != NULL) {
        Heap_Free((void *)3, *q);
        *q = NULL;
    }
}

void MultibootParent_OnParentState(MultibootParent *p, u16 aid, u32 event, NetPacketFriendData *arg) {
    switch (event) {
    case 2:
        if (p->masks.state == 2) {
            u32 e = OS_DisableInterrupts();
            p->masks.connected |= (u16)(1 << aid);
            OS_RestoreInterrupts(e);
            p->children[aid - 1].macAddress[0] = arg->friendData[6];
            p->children[aid - 1].macAddress[1] = arg->friendData[7];
            p->children[aid - 1].macAddress[2] = arg->friendData[8];
            p->children[aid - 1].macAddress[3] = arg->friendData[9];
            p->children[aid - 1].macAddress[4] = arg->friendData[10];
            p->children[aid - 1].macAddress[5] = arg->friendData[11];
            p->children[aid - 1].playerNo = aid;
        }
        break;
    case 3:
        if (MultibootParent_GetChildState((UnkStruct_02040d84 *)p, aid) == 6) {
            break;
        }
        ClearAll_02040a98(p, ~(1 << aid));
        if (p->masks.state == 4 && p->masks.connected == p->masks.rebooting) {
            MB_EndToIdle();
        }
        break;
    case 10:
        if (p->masks.state != 2) {
            if (MB_CommResponseRequest(aid, 0) == 0) {
                ClearAll_02040a98(p, ~(1 << aid));
                MB_DisconnectChild(aid);
            } else {
                u32 e = OS_DisableInterrupts();
                s32 m = ~(1 << aid);
                p->masks.requested &= (u16)m;
                p->masks.connected &= (u16)m;
                OS_RestoreInterrupts(e);
            }
        } else {
            s32 bit = 1 << aid;
            void *s;
            p->masks.requested |= (u16)bit;
            if (MB_CommResponseRequest(aid, 1) == 0) {
                ClearAll_02040a98(p, ~bit);
                MB_DisconnectChild(aid);
            }
            s = MB_CommGetChildUser(aid);
            if (s != NULL) {
                MI_CpuCopy8(s, ((u8 *)&p->children[aid - 1].user), 0x16);
            }
        }
        break;
    case 14: {
        s32 nbit;
        s32 bit = 1 << aid;
        nbit = ~bit;
        p->masks.requested &= (u16)nbit;
        p->masks.entry |= (u16)bit;
        if (MB_CommResponseRequest(aid, 2) == 0) {
            ClearAll_02040a98(p, nbit);
            MB_DisconnectChild(aid);
        } else {
            u32 e = OS_DisableInterrupts();
            p->masks.entry &= (u16)nbit;
            p->masks.downloading |= (u16)bit;
            OS_RestoreInterrupts(e);
        }
        break;
    }
    case 7: {
        s32 bit = 1 << aid;
        p->masks.downloading &= (u16)~bit;
        p->masks.bootable |= (u16)bit;
        break;
    }
    case 9: {
        s32 bit = 1 << aid;
        p->masks.bootable &= (u16)~bit;
        p->masks.rebooting |= (u16)bit;
        if (p->masks.state == 4 && p->masks.connected == p->masks.rebooting) {
            MB_EndToIdle();
        }
        break;
    }
    case 12:
        p->masks.state = (p->masks.state == 4) ? 5 : 0;
        if (P_F30(p) != NULL) {
            Free_02040a98(&P_F30(p));
        }
        if (P_F2C(p) != NULL) {
            NetHeap_Free((u8 *)P_F34(p), (s32)P_F2C(p));
            P_F2C(p) = NULL;
        }
        break;
    case 13:
        switch ((*(u16 *)&arg->header)) {
        case 1:
        case 2:
        case 9:
            p->masks.state = 7;
            break;
        case 8:
            break;
        }
        break;
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
        break;
    default:
        OS_Terminate();
        break;
    }
}

s32 MultibootParent_GetState(u8 *p0) {
    return *(u16 *)p0;
}

s32 MultibootParent_GetChildState(UnkStruct_02040d84 *p, u32 ch) {
    UnkStruct_02040d84 c;
    u32 e = OS_DisableInterrupts();
    u16 bit = 1 << ch;
    s32 ret = 1;
    if (!(p->f2 & bit)) {
        OS_RestoreInterrupts(e);
        return 0;
    }
    MI_CpuCopy8(p, &c, sizeof(c));
    OS_RestoreInterrupts(e);
    if (c.f4 & bit) {
        return 2;
    }
    if (c.f6 & bit) {
        return 3;
    }
    if (c.f8 & bit) {
        return 4;
    }
    if (c.fa & bit) {
        return 5;
    }
    if (c.fc & bit) {
        ret = 6;
    }
    return ret;
}

MultibootChildInfo *MultibootParent_GetChildInfo(MultibootParent *p, s32 i)
{
    if (p->masks.connected & (1 << i))
        return &p->children[i - 1];
    return (MultibootChildInfo *)NULL;
}

#define ENT(i) ((UnkEnt_02040e18 *)((u8 *)p + (i) * 0x1e))

BOOL MultibootParent_HasChildWithMacAddress(MultibootParent *p, const u8 *mac) {
    BOOL found = FALSE;
    u16 mask = p->masks.connected;
    s32 i;
    for (i = 1; i < 2; i++) {
        if (mask & (1 << i)) {
            BOOL e5 = FALSE;
            BOOL e4 = FALSE;
            BOOL e3 = FALSE;
            BOOL e2 = FALSE;
            BOOL e1 = FALSE;
            if (mac[0] == ENT(i)->mac[0] && mac[1] == ENT(i)->mac[1]) {
                e1 = TRUE;
            }
            if (e1 && mac[2] == ENT(i)->mac[2]) {
                e2 = TRUE;
            }
            if (e2 && mac[3] == ENT(i)->mac[3]) {
                e3 = TRUE;
            }
            if (e3 && mac[4] == ENT(i)->mac[4]) {
                e4 = TRUE;
            }
            if (e4 && mac[5] == ENT(i)->mac[5]) {
                e5 = TRUE;
            }
            if (e5) {
                found = TRUE;
                break;
            }
        }
    }
    return found;
}

static inline BOOL AllReady(MultibootParent *p) {
    u16 aid;
    if (p->masks.connected == 0) {
        return FALSE;
    }
    for (aid = 1; aid < 16; aid++) {
        if (p->masks.connected & (1 << aid)) {
            if (MB_CommIsBootable(aid) == 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

static inline void Stop(MultibootParent *p) {
    if (p->masks.state == 6 || p->masks.state == 0) {
        return;
    }
    if (p->masks.state == 5) {
        p->masks.state = 0;
    } else {
        p->masks.state = 6;
        MB_EndToIdle();
    }
}

BOOL MultibootParent_Update(MultibootParent *p, u32 arg) {
    switch (p->masks.state) {
    case 1:
        p->masks.state = 2;
        if (((s32 (*)(u16))MB_StartParentFromIdle)(arg)) {
            p->masks.state = 7;
        } else if (!MultibootParent_RegisterFile(p, (UnkArg_020408e8 *)&kMultibootGameInfo)) {
            OS_Terminate();
        }
        MB_SetSendVolatCallback((s32)MultibootParent_SendVolatileData, 0);
        break;
    case 3:
        if (AllReady(p)) {
            u16 pending = 0;
            u16 aid;
            for (aid = 1; aid < 16; aid++) {
                s32 bit = 1 << aid;
                if (p->masks.bootable & bit) {
                    if (MB_CommResponseRequest(aid, 3) == 0) {
                        u16 mask = ~bit;
                        u32 e = OS_DisableInterrupts();
                        p->masks.connected &= mask;
                        p->masks.requested &= mask;
                        p->masks.entry &= mask;
                        p->masks.downloading &= mask;
                        p->masks.bootable &= mask;
                        p->masks.rebooting &= mask;
                        OS_RestoreInterrupts(e);
                        MB_DisconnectChild(aid);
                    } else {
                        pending |= (u16)bit;
                    }
                }
            }
            if (pending == 0) {
                p->masks.state = 7;
            } else {
                p->masks.state = 4;
            }
        }
        break;
    case 5:
        return FALSE;
    case 7:
        Stop(p);
        break;
    }
    return TRUE;
}

void MultibootParent_SendVolatileData(s32 a) {
    if (a == (*(UnkStruct_020ec838 *)&kMultibootGameInfo).f14) {
        sMultibootVolatileCounter++;
        MB_SetUserVolatData(a, (const u8 *)&sMultibootVolatileCounter, 8);
    }
}

#pragma thumb reset

