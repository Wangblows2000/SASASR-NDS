#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mb/mb_common.h"
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/mb/mb_rw.h"
#include "libs/NitroSDK/mb/mb_task.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkBlk_020d1418 UnkBlk_020d1418;
typedef struct UnkBlk_020d1730 UnkBlk_020d1730;
typedef struct UnkReq_020d1bf0 UnkReq_020d1bf0;
typedef struct UnkWm_020d1418 UnkWm_020d1418;
typedef struct UnkWm_020d1730 UnkWm_020d1730;
typedef struct UnkWm_020d1adc UnkWm_020d1adc;

struct UnkBlk_020d1418 {
    u8 pad0[0x4e0];
    u16 f4e0;   /* 0x4e0 */
    u16 f4e2;   /* 0x4e2 */
    u16 f4e4;   /* 0x4e4 */
    u8 f4e6;    /* 0x4e6 */
    u8 pad4e7[0x5d4 - 0x4e7];
};

struct UnkWm_020d1418 {
    u8 pad0[0x1340];
    u8 f1340[15][0x16];  /* 0x1340 */
    u16 f148a[15];       /* 0x148a */
    u8 f14a8[15][4];     /* 0x14a8 */
    void (*cb)(u32, u32, u32); /* 0x14e4 */
    u32 state[15];       /* 0x14e8 */
    u8 pad1524[2];
    s8 f1526[15];        /* 0x1526 */
    u8 count;            /* 0x1535 */
    u16 mask;            /* 0x1536 */
    u8 pad1538[0x1754 - 0x1538];
    u16 f1754[15];       /* 0x1754 */
    u8 pad1772[0x186c - 0x1772];
    UnkBlk_020d1418 blk[16]; /* 0x186c */
};

struct UnkBlk_020d1730 {
    u8 pad0[0x4d4];
    MBGameRegistry *grp; /* 0x4d4 */
    u8 pad4d8[4];
    u16 f4dc;   /* 0x4dc */
    u16 f4de;   /* 0x4de */
    u16 f4e0;   /* 0x4e0 */
    u16 f4e2;   /* 0x4e2 */
    u16 f4e4;   /* 0x4e4 */
    u8 f4e6;    /* 0x4e6 */
    u8 pad4e7[0x5d4 - 0x4e7];
};

struct UnkWm_020d1730 {
    u8 pad0[0x1340];
    MBUserInfo info[15]; /* 0x1340 */
    u16 f148a[15];       /* 0x148a */
    u32 f14a8[15];       /* 0x14a8 */
    void *cb;            /* 0x14e4 */
    u32 state[15];       /* 0x14e8 */
    u8 pad1524[2];
    u8 f1526[15];        /* 0x1526 */
    u8 count;            /* 0x1535 */
    u16 mask;            /* 0x1536 */
    u8 pad1538[0x1754 - 0x1538];
    u16 f1754[15];       /* 0x1754 */
    u8 pad1772[0x186c - 0x1772];
    UnkBlk_020d1730 blk[16]; /* 0x186c */
};

struct UnkWm_020d1adc {
    u8 pad0[0x14e4];
    u32 state[16];             /* 0x14e4 */
    s8 group[16];              /* 0x1524 (entry 0 unused) */
    u8 pad1534[0x1788 - 0x1534];
    MBFileWork sub[16];   /* 0x1788 */
};

struct UnkReq_020d1bf0 {
    u32 top;
    u32 size;
    void *dst;
    u32 state;
};

#pragma thumb on

void MB_CommSetParentStateCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)&gMBParentWork);
    *(u32 *)((u8 *)t1 + 0x14e4) = p0;
    ((s32 (*)())OS_RestoreInterrupts)(t0, 0x14e4, t1);
}

void *MB_CommGetChildUser(u32 idx) {
    s32 e = OS_DisableInterrupts();
    if ((*(u8 * *)&gMBParentWork) != NULL && IsChildAidValid(idx)) {
        MI_CpuCopy8((*(u8 * *)&gMBParentWork) + 0x1340 + (idx - 1) * 0x16, (*(u8 * *)&gMBParentWork) + 0x1772, 0x16);
        OS_RestoreInterrupts(e);
        return (*(u8 * *)&gMBParentWork) + 0x1772;
    }
    OS_RestoreInterrupts(e);
    return NULL;
}

s32 MB_CommIsBootable(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)&gMBParentWork);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())IsChildAidValid)(p0, t0);
        if (t1 != 0) {
            if (*(u32 *)((u8 *)(*(u32 *)((u8 *)&gMBParentWork) + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x14e8) == 7) {
                return 1;
            }
        }
    }
    return 0;
}

BOOL MB_CommResponseRequest(u32 idx, u32 mode) {
    u16 b;
    u32 a;
    s32 e = OS_DisableInterrupts();
    switch (mode) {
    case 0:
        a = 10;
        b = 4;
        break;
    case 1:
        a = 10;
        b = 3;
        break;
    case 2:
        a = 14;
        b = 2;
        break;
    case 3:
        a = 7;
        b = 5;
        break;
    default:
        OS_RestoreInterrupts(e);
        return FALSE;
    }
    if (gMBParentWork != NULL && IsChildAidValid(idx)) {
        u32 i = idx - 1;
        u8 *w = (u8 *)gMBParentWork;
        if (a == ((u32 *)(w + 0x14e8))[i]) {
            ((u16 *)(w + 0x1754))[i] = b;
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

void MBi_CommChangeParentState(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())IsChildAidValid)();
    if (t0 != 0) {
        *(u32 *)((u8 *)(*(u32 *)((u8 *)&gMBParentWork) + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x14e8) = p1;
    }
    MBi_CommChangeParentStateCallbackOnly((void *)p0, (void *)p1, (void *)p2);
}

void MBi_CommChangeParentStateCallbackOnly(void *a, void *b, void *c) {
    void (*cb)(void *, void *, void *) = *(void (**)(void *, void *, void *))((*(u8 * *)&gMBParentWork) + 0x14e4);
    if (cb)
        cb(a, b, c);
}

#define BLK_020d1418(i) ((UnkBlk_020d1418 *)((u8 *)(*(UnkWm_020d1418 * *)&gMBParentWork) + (i) * 0x5d4 + 0x186c))
#define BLKF_020d1418(i, T, off) (*(T *)((u8 *)(*(UnkWm_020d1418 * *)&gMBParentWork) + (i) * 0x5d4 + (off)))

void MBi_CommParentCallback(int cmd, UnkArg_020d1418 *arg) {
    switch (cmd) {
    case 0x15:
        MBi_CommChangeParentState(0, 1, (s32)arg);
        break;
    case 0:
        if (arg->aid != 0 && arg->aid < 16) {
            MBi_CommChangeParentState(arg->aid, 2, (s32)arg);
        }
        break;
    case 1: {
        u16 aid = arg->aid;
        if (aid == 0 || aid >= 16) {
            break;
        }
        (*(UnkWm_020d1418 * *)&gMBParentWork)->f148a[aid - 1] = 0;
        MI_CpuFill8((*(UnkWm_020d1418 * *)&gMBParentWork)->f14a8[arg->aid - 1], 0, 4);
        MI_CpuFill8((*(UnkWm_020d1418 * *)&gMBParentWork)->f1340[arg->aid - 1], 0, 0x16);
        MBi_ClearParentPieceBuffer(arg->aid);
        (*(UnkWm_020d1418 * *)&gMBParentWork)->f1754[arg->aid - 1] = 0;
        aid = arg->aid;
        if ((*(UnkWm_020d1418 * *)&gMBParentWork)->f1526[aid - 1] != -1) {
            u32 bit = 1 << aid;
            u8 idx = (*(UnkWm_020d1418 * *)&gMBParentWork)->f1526[aid - 1];
            BLKF_020d1418(idx, u16, 0x1d4e) &= (u16)~bit;
            BLKF_020d1418(idx, u16, 0x1d50) |= (u16)bit;
            (*(UnkWm_020d1418 * *)&gMBParentWork)->f1526[aid - 1] = -1;
            BLKF_020d1418(idx, u16, 0x1d4c) &= (u16)~bit;
        }
        if ((*(UnkWm_020d1418 * *)&gMBParentWork)->mask & (1 << arg->aid)) {
            (*(UnkWm_020d1418 * *)&gMBParentWork)->count--;
            (*(UnkWm_020d1418 * *)&gMBParentWork)->mask &= (u16)~(1 << arg->aid);
        }
        if ((*(UnkWm_020d1418 * *)&gMBParentWork)->state[arg->aid - 1] == 8) {
            MBi_CommChangeParentState(arg->aid, 9, 0);
        }
        MBi_CommChangeParentState(arg->aid, 3, (s32)arg);
        (*(UnkWm_020d1418 * *)&gMBParentWork)->state[arg->aid - 1] = 0;
        break;
    }
    case 3:
        MBi_CommParentRecvData(arg);
        break;
    case 0x11:
        break;
    case 0x19:
        MBi_CommParentSendData();
        break;
    case 0x1c: {
        u8 i;
        for (i = 0; i < 16; i++) {
            UnkWm_020d1418 *w = (*(UnkWm_020d1418 * *)&gMBParentWork);
            if (*((u8 *)w + i * 0x5d4 + 0x1d52) != 0 && *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d50) != 0) {
                MB_UpdateGameInfoMember((u8 *)&w->blk[i], w->f1340, *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d4e), *(u16 *)((u8 *)w + i * 0x5d4 + 0x1d50));
                BLKF_020d1418(i, u16, 0x1d50) = 0;
            }
        }
        MB_SendGameInfoBeacon((void *)MBi_GetGgid(), (void *)MBi_GetTgid(), MBi_GetAttribute());
        break;
    }
    case 0xff:
        switch (arg->err) {
        case 1:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            MBi_CommCallParentError(0, 9);
            break;
        case 0:
        case 2:
        case 3:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            MBi_CommCallParentError(0, 8);
            break;
        }
        break;
    case 0x100:
        switch (arg->apiid) {
        case 0:
        case 7:
        case 8:
        case 13:
        case 14:
        case 15:
        case 17:
        case 18:
        case 21:
        case 25:
        case 29:
            MBi_CommCallParentError(0, 9);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
        case 11:
        case 12:
        case 16:
        case 19:
        case 20:
        case 22:
        case 23:
        case 24:
        case 26:
        case 27:
        case 28:
        default:
            MBi_CommCallParentError(0, 8);
            break;
        }
        break;
    }
    if (cmd == 0x11) {
        void (*cb)(u32, u32, u32) = (*(UnkWm_020d1418 * *)&gMBParentWork)->cb;
        MIi_CpuClearFast(0, (*(UnkWm_020d1418 * *)&gMBParentWork), 0x7d00);
        (*(UnkWm_020d1418 * *)&gMBParentWork) = 0;
        if (cb != 0) {
            cb(0, 0xc, 0);
        }
    }
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_rotateloops off
void MBi_CommParentRecvDataPerChild(u16 *p, u16 aid) {
    MBCommChildBlockHeader hdr;
    MBCommRequestData pkt;
    u8 *data;
    u32 state;

    if (aid == 0 || aid > 15) {
        return;
    }
    data = MBi_SetRecvBufferFromChild((u8 *)p + 0xa, (u8 *)&hdr, aid);
    state = (*(UnkWm_020d1730 * *)&gMBParentWork)->state[aid - 1];
    switch (hdr.type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 11:
        break;
    case 7:
        if (data == 0) {
            break;
        }
        if (state == 2) {
            MI_CpuCopy8(data, &pkt, 0x1d);
            (*(UnkWm_020d1730 * *)&gMBParentWork)->f14a8[aid - 1] = pkt.ggid;
            (*(UnkWm_020d1730 * *)&gMBParentWork)->f148a[aid - 1] = pkt.version;
            MI_CpuCopy8(&pkt.user, &(*(UnkWm_020d1730 * *)&gMBParentWork)->info[aid - 1], 0x16);
            (*(UnkWm_020d1730 * *)&gMBParentWork)->info[aid - 1].playerNo = aid;
            MBi_CommChangeParentState(aid, 10, (s32)&pkt.user);
        }
        if (state == 10) {
            u8 i;
            u8 cnt = 0;
            u8 idx = data[0x1c];
            if (idx >= 16 || (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4e6 == 0 ||
                (*(UnkWm_020d1730 * *)&gMBParentWork)->f14a8[aid - 1] != (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].grp->ggid) {
                (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] = 4;
            } else {
                for (i = 0; i < 16; i++) {
                    if ((*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4e2 & (1 << i)) {
                        cnt++;
                    }
                }
                if (cnt >= (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].grp->maxPlayerNum) {
                    (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] = 0;
                    MBi_CommChangeParentState(aid, 11, 0);
                    return;
                }
            }
            switch ((*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1]) {
            case 3: {
                u32 bit = 1 << aid;
                if ((*(UnkWm_020d1730 * *)&gMBParentWork)->mask & bit) {
                    break;
                }
                (*(UnkWm_020d1730 * *)&gMBParentWork)->count++;
                (*(UnkWm_020d1730 * *)&gMBParentWork)->mask |= (u16)bit;
                (*(UnkWm_020d1730 * *)&gMBParentWork)->f1526[aid - 1] = idx;
                (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4e2 |= (u16)bit;
                (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4e4 |= (u16)bit;
                (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] = 0;
                MBi_CommChangeParentState(aid, 5, 0);
                return;
            }
            case 4:
                (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] = 0;
                MBi_CommChangeParentState(aid, 4, 0);
                return;
            }
        }
        break;
    case 8:
        if (state == 5) {
            MBi_CommChangeParentState(aid, 14, 0);
            return;
        }
        if (state == 14 && (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] == 2) {
            u8 idx = (*(UnkWm_020d1730 * *)&gMBParentWork)->f1526[aid - 1];
            (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4e0 |= (u16)(1 << aid);
            (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4dc = 0;
            (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] = 0;
            MBi_CommChangeParentState(aid, 6, 0);
            return;
        }
        break;
    case 9:
        if (state == 6) {
            u8 idx = (*(UnkWm_020d1730 * *)&gMBParentWork)->f1526[aid - 1];
            if (idx != 0xff) {
                (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4de = MBi_calc_nextblock((*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4de, hdr.u.next.blockNo);
                sNextBlockFlags_mb_parent |= 1 << idx;
                return;
            }
        }
        break;
    case 10:
        if (state == 6) {
            u8 idx = (*(UnkWm_020d1730 * *)&gMBParentWork)->f1526[aid - 1];
            if (idx != 0xff) {
                (*(UnkWm_020d1730 * *)&gMBParentWork)->blk[idx].f4e0 &= (u16)~(1 << aid);
                MBi_CommChangeParentState(aid, 7, 0);
                return;
            }
        } else if (state == 7 && (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] == 5) {
            (*(UnkWm_020d1730 * *)&gMBParentWork)->f1754[aid - 1] = 0;
            MBi_CommChangeParentState(aid, 8, 0);
        }
        break;
    }
}

#pragma thumb reset
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_rotateloops reset

#pragma thumb on

void MBi_CommParentRecvData(void *arg) {
    u16 i;
    for (i = 0; i < 16; i++) {
        if (*((*(u8 * *)&gMBParentWork) + i * 0x5d4 + 0x1d52)) {
            *(u16 *)((*(u8 * *)&gMBParentWork) + i * 0x5d4 + 0x1d4a) = 0;
        }
    }
    sNextBlockFlags_mb_parent = 0;
    for (i = 1; i <= 15; i++) {
        u16 *p = (u16 *)WM_ReadMPData(arg, i);
        if (p != NULL && *p != 0xffff && *p != 0) {
            MBi_CommParentRecvDataPerChild(p, i);
        }
    }
}

void MBi_CommParentSendMsg(u8 v, u32 arg) {
    u8 tmp[5];
    tmp[0] = v;
    MBi_MakeParentSendBuffer((const MBCommParentBlockHeader *)tmp, (u8 *)gMBParentWork);
    MBi_FlushAndSendMP(6, arg, (s32)gMBParentWork);
}

int MBi_CommParentSendDLFileInfo(void) {
    u8 cnt[16];
    MBCommParentBlockHeader req;
    u16 i;
    UnkWm_020d1adc *p;
    s8 found = -1;
    u16 mask = 0;
    u8 j;
    u8 k;
    void *dst;

    MI_CpuFill8(cnt, 0, 16);
    p = (*(UnkWm_020d1adc * *)&gMBParentWork);
    for (i = 1; i <= 15; i++) {
        if (p->state[i] == 5) {
            cnt[p->group[i + 1]]++;
        }
    }
    k = sLastSentFileInfo_mb_parent;
    for (j = 0; j < 16; j++) {
        k = (u8)((k + 1) % 16);
        if (p->sub[k].isActive && cnt[k]) {
            found = (s8)k;
            break;
        }
    }
    if (found == -1) {
        return 0x15;
    }
    sLastSentFileInfo_mb_parent = found;
    for (i = 1; i <= 15; i++) {
        if (p->state[i] == 5 && found == p->group[i + 1]) {
            mask |= (u16)(1 << i);
        }
    }
    req.type = 3;
    req.fileId = found;
    dst = MBi_MakeParentSendBuffer(&req, (u8 *)p);
    if (dst) {
        MI_CpuCopy8(&(*(UnkWm_020d1adc * *)&gMBParentWork)->sub[found], dst, 0xe4);
    }
    return ((int (*)(u32, u32, UnkWm_020d1adc *))MBi_FlushAndSendMP)(0xea, mask, (*(UnkWm_020d1adc * *)&gMBParentWork));
}

void MBi_ReloadCache(MBiTaskInfo *cmd) {
    UnkReq_020d1bf0 *req;
    u32 size;
    MBiCacheList *owner;
    void *arc;
    FSFile file;
    FSFile *f;
    req = (UnkReq_020d1bf0 *)cmd->param[0];
    owner = (MBiCacheList *)cmd->param[1];
    size = req->size;
    arc = FS_FindArchive(owner->archiveName, (const char *)owner->archiveNameLength);
    if (arc == NULL) {
        arc = owner->archive;
    }
    f = &file;
    FS_InitFile((UnkStruct_020cb280 *)f);
    if (FS_OpenFileDirect(f, arc, req->top, req->top + size, -1)) {
        if (size == FS_ReadFile(f, req->dst, size)) {
            req->state = 2;
        }
        FS_CloseFile((s32)&file);
    }
    if (req->state != 2) {
        req->top = 0;
        req->state = 2;
    }
}

#pragma thumb reset

