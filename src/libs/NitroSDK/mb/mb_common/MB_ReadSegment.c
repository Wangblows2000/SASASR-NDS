#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x48];
} UnkFile_020d2078;

typedef struct {
    u8 pad0[0x12];
    u8 f12;
} UnkRomHdr_020d2078;

typedef struct {
    u32 addr;
    u32 len;
} UnkRange_020d2078;

typedef struct {
    u8 pad0[0x10];
    u8 name[4];
    u32 nameLen;
    void *arc;
    u8 pad1c[0x48 - 0x1c];
    u8 *f48;
} UnkSeg_020d2078;

typedef struct {
    u32 base;
    u32 f4;
    u32 f8;
    u32 len;
} UnkRel_020d2078;

typedef struct {
    u32 f0;
    u32 arm9;
    u32 arm7;
    u32 fc;
} UnkAuth_020d2078;

extern UnkRange_020d2078 sSecureAreaRangesNtr_mb_common[];
extern UnkRange_020d2078 sSecureAreaRangesTwl_mb_common[];
extern UnkRange_020d2078 *sSecureAreaRanges_mb_common;
extern u8 data_02113c54[];
void AutoloadCallback(void);

UnkRomHdr_020d2078 *CARD_GetOwnRomHeader(void);
u32 FS_GetFilePosition(void *f);
s32 FS_ReadFile(void *f, void *buf, s32 len);
BOOL FS_SeekFile(void *f, s32 off, s32 whence);
void FS_InitFile(void *f);
void *FS_FindArchive(void *name, u32 n);
BOOL FS_OpenFileDirect(void *f, void *arc, u32 top, u32 bottom, u32 id);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void *CARDi_GetOwnSignature(void);
void MBi_InitCache(void *seg);
void MBi_AttachCacheBuffer(void *seg, u32 addr, u32 size, void *buf, u32 mode);
u32 FS_GetFileImageTop(void *f);
BOOL FS_CloseFile(void *f);
void MBi_CopySecureAreaRange(UnkRel_020d2078 *r, u32 lo, u32 hi, BOOL first);
void DC_FlushRange(void *p, u32 n);

static inline void func_020d2078_name(UnkSeg_020d2078 *seg, void *file) {
    u8 *name = *(u8 **)((u8 *)file + 8);
    int i;
    for (i = 0; i < 3 && (s8)name[i] != 0; i++) {
    }
    MI_CpuCopy8(name, seg->name, i);
    seg->nameLen = i;
    seg->arc = name;
}

BOOL MB_ReadSegment(void *file, u8 *buf, u32 len) {
    UnkFile_020d2078 f;
    UnkRel_020d2078 q;
    BOOL ret = FALSE;
    BOOL own;
    u32 rest;
    u32 base;
    UnkSeg_020d2078 *seg;
    UnkAuth_020d2078 *auth;
    u8 *p;
    u32 romSize;
    u8 *hdr;

    if (file == NULL) {
        if (!(CARD_GetOwnRomHeader()->f12 & 2)) {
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
            if (!FS_OpenFileDirect(file, FS_FindArchive(data_02113c54, 3), 0, romSize + 0x88, (u32)-1)) {
                return FALSE;
            }
            base = FS_GetFilePosition(file);
            MI_CpuCopy8(hdr, buf, 0x160);
            *(u32 *)(buf + 0x60) |= 0x00406000;
        }
        if (rest >= 0x88) {
            if (own) {
                MI_CpuCopy8(CARDi_GetOwnSignature(), p, 0x88);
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
            seg = (UnkSeg_020d2078 *)p;
            MBi_InitCache(seg);
            rest -= 0x70;
            p += 0x70;
            MBi_AttachCacheBuffer(seg, 0, 0x160, buf, 3);
            func_020d2078_name(seg, file);
        } else {
            rest = 0;
        }
        if (rest >= 0x10) {
            auth = (UnkAuth_020d2078 *)p;
            auth->f0 = 0;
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
            MBi_AttachCacheBuffer(seg, auth->arm9, *(u32 *)(buf + 0x2c), p, 3);
            size = *(u32 *)(buf + 0x2c);
            FS_SeekFile(file, auth->arm7 - top, 0);
            FS_ReadFile(file, p + size, *(u32 *)(buf + 0x3c));
            MBi_AttachCacheBuffer(seg, auth->arm7, *(u32 *)(buf + 0x3c), p + size, 3);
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
            MBi_AttachCacheBuffer(seg, addr, 0x4400, p, 3);
            FS_SeekFile(file, addr + 0x4400 - top, 0);
            FS_ReadFile(file, p + 0x4400, 0x4400);
            MBi_AttachCacheBuffer(seg, addr + 0x4400, 0x4400, p + 0x4400, 2);
            FS_SeekFile(file, addr + 0x8800 - top, 0);
            FS_ReadFile(file, p + 0x8800, 0x4400);
            MBi_AttachCacheBuffer(seg, addr + 0x8800, 0x4400, p + 0x8800, 2);
            ret = TRUE;
        }
        FS_SeekFile(file, base, 0);
        if (own) {
            FS_CloseFile(&f);
            if (ret) {
                UnkRange_020d2078 *r;
                r = sSecureAreaRanges_mb_common;
                q.base = *(u32 *)(buf + 0x20);
                q.f4 = *(u32 *)(buf + 0x28) - *(u32 *)(buf + 0x20);
                q.f8 = (u32)seg->f48 - *(u32 *)(buf + 0x20);
                q.len = len;
                MBi_CopySecureAreaRange(&q, 0x4000, 0x8000, TRUE);
                for (; ((u32 *)r)[1] != 0; r++) {
                    MBi_CopySecureAreaRange(&q, r->addr, r->addr + r->len, FALSE);
                }
                {
                    u8 *d = seg->f48;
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
