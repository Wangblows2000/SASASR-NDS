#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_common.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/card/card_rom.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/init/crt0.h"
#include "libs/NitroSDK/mb/mb_cache.h"
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/mb/mb_parent.h"
#include "libs/NitroSDK/mb/mb_task.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkEnt_020d247c UnkEnt_020d247c;
typedef struct UnkRomHdr_020d2078 UnkRomHdr_020d2078;
typedef struct UnkStruct_020d2020 UnkStruct_020d2020;
typedef struct UnkWork_020d247c UnkWork_020d247c;

struct UnkStruct_020d2020 {
    u8 pad0[0x2c];
    u32 arm9_size;
    u8 pad30[0xc];
    u32 arm7_size;
    u8 pad40[0x20];
};

struct UnkRomHdr_020d2078 {
    u8 pad0[0x12];
    u8 f12;
};

struct UnkEnt_020d247c {
    u8 f0[0xc4];
    u8 fc4[0x20];
    u8 fe4[0x597 - 0xe4];
    u8 f597;
    u8 f598;
    u8 f599;
    u8 pad59a[0x5a4 - 0x59a];
    u8 blk[0x14];
    u8 *file;
    u8 *buf;
    u8 pad5c0[6];
    u16 f5c6;
    u8 pad5c8[2];
    u8 active;
    u8 pad5cb;
    u8 *f5cc;
    u8 *f5d0;
};

struct UnkWork_020d247c {
    u8 pad0[0x1300];
    u8 f1300[0x1524 - 0x1300];
    u8 num;
    u8 pad1525[0x1788 - 0x1525];
    UnkEnt_020d247c ent[16];
    u8 pad[0x74e0 - 0x1788 - 16 * 0x5d4];
    u8 f74e0[0x800];
    u8 f7ce0[4];
};

#pragma thumb on

void MB_ReadMultiBootParentBssDesc(u8 *p, u16 a, u16 b, BOOL c, BOOL d) {
    MI_CpuCopy8(*(u16 *)0x02fffc40 == 2 ? (void *)0x02fffc42 : NULL, p, 0x3c);
    *(u16 *)(p + 0x3c) = 0x10;
    *(u16 *)(p + 0x40) = 1;
    *(u8 *)(p + 0x42) = 0;
    *(u32 *)(p + 0x44) = *(u16 *)(p + 0xc) | (*(u16 *)(p + 0xe) << 16);
    *(u16 *)(p + 0x48) = *(u16 *)(p + 0x10);
    *(u8 *)(p + 0x4a) = 0;
    *(u16 *)(p + 0x4c) = a;
    *(u16 *)(p + 0x4e) = b;
    *(u8 *)(p + 0x4b) = (c ? 4 : 0) | (d ? 8 : 0) | 1;
}

u32 MB_GetSegmentLength(void *file) {
    u8 buf[0x60];
    UnkStruct_020d2020 *hdr = NULL;
    u32 len = 0;
    if (file != NULL) {
        u32 pos = FS_GetFilePosition(file);
        if ((u32)FS_ReadFile(file, buf, 0x60) >= 0x60) {
            hdr = (UnkStruct_020d2020 *)buf;
        }
        FS_SeekFile(file, pos, 0);
    } else {
        hdr = (UnkStruct_020d2020 *)0x02fffe00;
    }
    if (hdr != NULL) {
        len = hdr->arm9_size + 0x268 + hdr->arm7_size;
        if (len < 0x10000) {
            len = 0x10000;
        }
    }
    return len;
}

#pragma opt_propagation off

static inline void func_020d2078_name(MBiCacheList *seg, void *file) {
    u8 *name = *(u8 **)((u8 *)file + 8);
    int i;
    for (i = 0; i < 3 && (s8)name[i] != 0; i++) {
    }
    MI_CpuCopy8(name, ((u8 *)&seg->archiveName), i);
    seg->archiveNameLength = i;
    seg->archive = name;
}

BOOL MB_ReadSegment(void *file, u8 *buf, u32 len) {
    FSFile f;
    MBModuleImage q;
    BOOL ret = FALSE;
    BOOL own;
    u32 rest;
    u32 base;
    MBiCacheList *seg;
    MBCardMapping *auth;
    u8 *p;
    u32 romSize;
    u8 *hdr;

    if (file == NULL) {
        if (!(((UnkRomHdr_020d2078 * (*)(void))CARD_GetOwnRomHeader)()->f12 & 2)) {
            sSecureAreaRanges_mb_common = sSecureAreaRangesNtr_mb_common;
        } else {
            sSecureAreaRanges_mb_common = sSecureAreaRangesTwl_mb_common;
        }
    }
    if (len >= 0x164) {
        own = FALSE;
        seg = NULL;
        auth = NULL;
        p = buf + 0x160;
        rest = len - 0x160;
        if (file != NULL) {
            base = FS_GetFilePosition(file);
            if (FS_ReadFile(file, buf, 0x160) < 0x160) {
                rest = 0;
            }
            romSize = *(u32 *)(buf + 0x80);
            if (romSize == 0) {
                romSize = 0x1000000;
            }
        } else {
            hdr = (u8 *)0x02fffe00;
            romSize = *(u32 *)(hdr + 0x80);
            if (romSize == 0) {
                romSize = 0x1000000;
            }
            own = TRUE;
            file = &f;
            FS_InitFile(file);
            if (!FS_OpenFileDirect(file, FS_FindArchive(data_02113c54, (const char *)3), 0, romSize + 0x88, (u32)-1)) {
                return FALSE;
            }
            base = FS_GetFilePosition(file);
            MI_CpuCopy8(hdr, buf, 0x160);
            *(u32 *)(buf + 0x60) |= 0x00406000;
        }
        if (rest >= 0x88) {
            if (own) {
                MI_CpuCopy8((const void *)CARDi_GetOwnSignature(), p, 0x88);
            } else {
                FS_SeekFile(file, base + romSize, 0);
                FS_ReadFile(file, p, 0x88);
            }
            p += 0x88;
            rest -= 0x88;
        } else {
            rest = 0;
        }
        if (rest >= 0x70) {
            seg = (MBiCacheList *)p;
            MBi_InitCache((s32)seg);
            rest -= 0x70;
            p += 0x70;
            MBi_AttachCacheBuffer((u8 *)seg, 0, 0x160, (u32)buf, 3);
            func_020d2078_name(seg, file);
        } else {
            rest = 0;
        }
        if (rest >= 0x10) {
            auth = (MBCardMapping *)p;
            auth->romHeader = 0;
            auth->arm9 = *(u32 *)(buf + 0x20) + (base + FS_GetFileImageTop(file));
            auth->arm7 = *(u32 *)(buf + 0x30) + (base + FS_GetFileImageTop(file));
            p += 0x10;
            rest -= 0x10;
        } else {
            rest = 0;
        }
        if (rest >= *(u32 *)(buf + 0x2c) + *(u32 *)(buf + 0x3c)) {
            u32 top = FS_GetFileImageTop(file);
            u32 size = *(u32 *)(buf + 0x2c);
            u8 *dst = p;
            u32 ofs = auth->arm9 - top;
            if (own && ofs < 0x8000) {
                u32 d = 0x8000 - ofs;
                size -= d;
                dst = p + d;
                ofs = 0x8000;
            }
            FS_SeekFile(file, ofs, 0);
            FS_ReadFile(file, dst, size);
            MBi_AttachCacheBuffer((u8 *)seg, auth->arm9, *(u32 *)(buf + 0x2c), (u32)p, 3);
            size = *(u32 *)(buf + 0x2c);
            FS_SeekFile(file, auth->arm7 - top, 0);
            FS_ReadFile(file, p + size, *(u32 *)(buf + 0x3c));
            MBi_AttachCacheBuffer((u8 *)seg, auth->arm7, *(u32 *)(buf + 0x3c), (u32)(p + size), 3);
            ret = TRUE;
        } else if (rest >= 0xcc00) {
            u32 top = FS_GetFileImageTop(file);
            u32 size;
            u8 *dst = p;
            u32 addr = auth->arm9;
            u32 ofs = addr - top;
            size = 0x4400;
            if (own && ofs < 0x8000) {
                u32 d = 0x8000 - ofs;
                size -= d;
                dst = p + d;
                ofs = 0x8000;
            }
            FS_SeekFile(file, ofs, 0);
            FS_ReadFile(file, dst, size);
            MBi_AttachCacheBuffer((u8 *)seg, addr, 0x4400, (u32)p, 3);
            FS_SeekFile(file, addr + 0x4400 - top, 0);
            FS_ReadFile(file, p + 0x4400, 0x4400);
            MBi_AttachCacheBuffer((u8 *)seg, addr + 0x4400, 0x4400, (u32)(p + 0x4400), 2);
            FS_SeekFile(file, addr + 0x8800 - top, 0);
            FS_ReadFile(file, p + 0x8800, 0x4400);
            MBi_AttachCacheBuffer((u8 *)seg, addr + 0x8800, 0x4400, (u32)(p + 0x8800), 2);
            ret = TRUE;
        }
        FS_SeekFile(file, base, 0);
        if (own) {
            FS_CloseFile((s32)&f);
            if (ret) {
                MBSecureAreaRange *r;
                r = sSecureAreaRanges_mb_common;
                q.base = *(u32 *)(buf + 0x20);
                q.src = (u8 *)(*(u32 *)(buf + 0x28) - *(u32 *)(buf + 0x20));
                q.dst = (u8 *)((u32)seg->slots[1].ptr - *(u32 *)(buf + 0x20));
                q.size = len;
                MBi_CopySecureAreaRange(&q, 0x4000, 0x8000, TRUE);
                for (; ((u32 *)r)[1] != 0; r++) {
                    MBi_CopySecureAreaRange(&q, r->start, r->start + r->length, FALSE);
                }
                {
                    u8 *d = seg->slots[1].ptr;
                    u32 off = (u32)AutoloadCallback - *(u32 *)(buf + 0x28);
                    *(u32 *)(d + off) = 0xe12fff1e;
                }
            }
        }
        if (ret) {
            DC_FlushRange(buf, len);
        }
    }
    return ret;
}

#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

void MBi_CopySecureAreaRange(MBModuleImage *s, u32 start, u32 end, BOOL clear) {
    if (start < 0x4000) {
        start = 0x4000;
    }
    if (end > 0x8000) {
        end = 0x8000;
    }
    if (start < s->base) {
        start = s->base;
    }
    if (end > s->base + s->size) {
        end = s->base + s->size;
    }
    if (start < end) {
        if (clear) {
            MI_CpuFill8(s->dst + start, 0, end - start);
        } else {
            MI_CpuCopy8(s->src + start, s->dst + start, end - start);
        }
    }
}

BOOL MB_RegisterFile(u8 *file, u8 *buf) {
    u8 idx = 0xff;
    u32 irq;
    u8 i;
    UnkWork_020d247c *w;
    UnkEnt_020d247c *ents;

    irq = OS_DisableInterrupts();
    if (!MBi_IsStarted()) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    w = (*(UnkWork_020d247c * *)&gMBParentWork);
    if (w->num + 1 > 16) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    for (i = 0; i < 16; i++) {
        if (w->ent[i].file == file) {
            OS_RestoreInterrupts(irq);
            return FALSE;
        }
        if (w->ent[i].active == 0) {
            idx = i;
            break;
        }
    }
    if (i == 16) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    w->ent[idx].file = file;
    ents = (*(UnkWork_020d247c * *)&gMBParentWork)->ent;
    MBi_MakeDownloadFileInfo((UnkStruct_020d2640 *)&ents[idx], buf);
    MI_CpuCopy8(file + 0x1c, ents[idx].fc4, 0x20);
    if (!MBi_get_blockinfotable((MbBlkInfo_w48 *)(*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].blk, (MBFileWork *)&ents[idx])) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    MB_MakeGameInfo((*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].fe4, (MBGameRegistry *)file, (*(UnkWork_020d247c * *)&gMBParentWork)->f1300);
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].f599 = idx;
    MB_AddGameInfo((*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].fe4);
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].f597 = sFileCount_mb_common++;
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].f5c6 = 1;
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].buf = buf;
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].f5cc = buf + 0x1e8;
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].f5d0 = buf + 0x258;
    if (*(u32 *)((*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].f5cc + 0x6c) != 0 && !MBi_IsTaskAvailable()) {
        MBi_InitTaskInfo((s32)(*(UnkWork_020d247c * *)&gMBParentWork)->f7ce0);
        MBi_InitTaskThread((s32)(*(UnkWork_020d247c * *)&gMBParentWork)->f74e0, 0x800);
    }
    (*(UnkWork_020d247c * *)&gMBParentWork)->ent[idx].active = 1;
    (*(UnkWork_020d247c * *)&gMBParentWork)->num++;
    OS_RestoreInterrupts(irq);
    return TRUE;
}

void MBi_MakeDownloadFileInfo(UnkStruct_020d2640 *dst, const u8 *hdr) {
    u32 addr = 0x022c0000;
    s32 i;
    dst->entry9 = *(const u32 *)(hdr + 0x24);
    dst->entry7 = *(const u32 *)(hdr + 0x34);
    {
        const u32 *k = sSegmentType_mb_common;
        u8 *seg = dst->seg[0];
        for (i = 0; i < 3; i++) {
            MBi_MakeSegmentInfo(hdr, k, (UnkStruct_020d2690_Out *)seg, &addr);
            seg += 0x10;
            k++;
        }
    }
    dst++;
    MI_CpuCopy8(hdr + 0x160, dst, 0x88);
}

static inline void Check(const MBSecureAreaRange *r, BOOL *err, BOOL *flag) {
    u32 size = r->length;
    u32 a = r->start;
    u32 end = a + size;
    if (a >= 0x2000000 && a < 0x23fe800) {
        if (end > 0x2300000) {
            if (end < 0x23fe800 && size <= 0x40000)
                *flag = TRUE;
            else
                *err = TRUE;
        }
    } else if (a >= 0x37f8000 && a < 0x380f000) {
        if (end <= 0x380f000)
            *flag = TRUE;
        else
            *err = TRUE;
    } else {
        *err = TRUE;
    }
}
void MBi_MakeSegmentInfo(const u8 *obj, const u32 *type, UnkStruct_020d2690_Out *out, u32 *pos) {
    switch (*type) {
    case 0: {
        const MBSecureAreaRange *r = (const MBSecureAreaRange *)(obj + 0x28);
        u32 a = r->start;
        if (a >= 0x2000000 && a < 0x22c0000 && a + r->length <= 0x22c0000) {
            out->size = r->length;
            out->b = a;
            out->a = a;
            out->flags &= ~1;
        } else {
            OS_Terminate();
        }
        break;
    }
    case 1: {
        const MBSecureAreaRange *r = (const MBSecureAreaRange *)(obj + 0x38);
        BOOL err = FALSE;
        BOOL flag = FALSE;
        Check(r, &err, &flag);
        if (err == TRUE)
            OS_Terminate();
        {
            u32 size = r->length;
            u32 a = r->start;
            out->size = size;
            out->b = a;
            if (!flag) {
                out->a = a;
            } else {
                out->a = *pos;
                *pos += size;
            }
        }
        out->flags = (out->flags & ~1) | 1;
        break;
    }
    case 2:
        out->size = 0x160;
        out->b = 0x27ffe00;
        out->a = 0x27ffe00;
        out->flags &= ~1;
        break;
    }
}

BOOL MBi_get_blockinfotable(MbBlkInfo_w48 *info, MBFileWork *hdr) {
    u16 *blk = info->blk;
    u32 sum = 0;
    u8 i;
    if (hdr == NULL) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        info->ofs[i] = sum;
        sum += ((MbSeg_w48 *)&hdr->downloadInfo.header.segments)[i].size;
    }
    blk[0] = 0;
    for (i = 0; i < 3; i++) {
        u16 nb;
        MbSeg_w48 *seg = &((MbSeg_w48 *)&hdr->downloadInfo.header.segments)[i];
        nb = blk[i] + (u16)((seg->size + *(u32 *)((*(u8 * *)&gMBParentWork) + 0x1318) - 1) / *(u32 *)((*(u8 * *)&gMBParentWork) + 0x1318));
        if (!IsAbleToLoad(i, seg->load, seg->size)) {
            return FALSE;
        }
        if (i < 2) {
            blk[i + 1] = nb;
        } else {
            info->blk[3] = nb;
        }
    }
    return TRUE;
}

BOOL MBi_get_blockinfo(MBBlockInfo *out, MbBlkInfo_w48 *info, u32 blk, MbFileHdr_w48 *hdr) {
    MbSeg_w48 *seg;
    u32 o;
    s8 i;
    if (blk >= info->blk[3]) {
        return FALSE;
    }
    for (i = 2; i >= 0; i--) {
        if (blk >= info->blk[i]) {
            break;
        }
    }
    if (i < 0) {
        return FALSE;
    }
    blk -= info->blk[i];
    o = blk * *(u32 *)((*(u8 * *)&gMBParentWork) + 0x1318);
    seg = &hdr->seg[i];
    out->size = seg->size - o;
    if (out->size > *(u32 *)((*(u8 * *)&gMBParentWork) + 0x1318)) {
        out->size = *(u32 *)((*(u8 * *)&gMBParentWork) + 0x1318);
    }
    out->offset = o + info->ofs[i];
    out->childAddress = o + seg->addr;
    out->segmentNo = i;
    return TRUE;
}

BOOL MBi_IsAbleToRecv(s32 seg, u32 addr, u32 len) {
    switch (sSegmentType_mb_common[seg]) {
    case 2:
        if (addr >= 0x027ffe00 && addr + len <= 0x027fff60) {
            return TRUE;
        }
        break;
    case 0:
        if (addr >= 0x02000000 && addr + len <= 0x022c0000) {
            return TRUE;
        }
        break;
    case 1:
        if (addr >= 0x022c0000 && addr + len <= 0x02300000) {
            return TRUE;
        }
        if (addr >= 0x02000000 && addr + len <= 0x02300000) {
            return TRUE;
        }
        break;
    default:
        return FALSE;
    }
    return FALSE;
}

BOOL IsAbleToLoad(s32 seg, u32 addr, u32 len) {
    switch (sSegmentType_mb_common[seg]) {
    case 0:
    case 2:
        return MBi_IsAbleToRecv(seg, addr, len);
    case 1:
        if (addr >= 0x02000000 && addr < 0x023fe800) {
            u32 end = addr + len;
            if (addr < 0x02300000 && end > 0x02300000) {
                return FALSE;
            }
            if (end <= 0x02300000) {
                return TRUE;
            }
            if (end < 0x023fe800 && len <= 0x40000) {
                return TRUE;
            }
            return FALSE;
        }
        if (addr >= 0x037f8000 && addr < 0x0380f000) {
            if (addr + len <= 0x0380f000) {
                return TRUE;
            }
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }
    return FALSE;
}

void MBi_FlushAndSendMP(s32 p0, s32 p1, s32 p2) {
    DC_FlushRange((void *)p2, ((s32)((u8 *)p0 + 0x1f) & ~0x1f));
    DC_WaitWriteBufferEmpty();
    MBi_SendMP(p2, p0, p1);
}

#pragma thumb reset

