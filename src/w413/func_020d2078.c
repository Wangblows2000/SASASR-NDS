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

extern UnkRange_020d2078 data_02102864[];
extern UnkRange_020d2078 data_0210287c[];
extern UnkRange_020d2078 *data_02113c50;
extern u8 data_02113c54[];
void AutoloadCallback(void);

UnkRomHdr_020d2078 *func_020c9594(void);
u32 func_020cb410(void *f);
s32 func_020cb45c(void *f, void *buf, s32 len);
BOOL func_020cb444(void *f, s32 off, s32 whence);
void func_020cb280(void *f);
void *func_020cabbc(void *name, u32 n);
BOOL func_020cb318(void *f, void *arc, u32 top, u32 bottom, u32 id);
void func_020d5208(const void *src, void *dst, u32 n);
void *func_020ca4a4(void);
void func_020d4524(void *seg);
void func_020d4530(void *seg, u32 addr, u32 size, void *buf, u32 mode);
u32 func_020cc480(void *f);
BOOL func_020cb3b8(void *f);
void func_020d2428(UnkRel_020d2078 *r, u32 lo, u32 hi, BOOL first);
void func_020d752c(void *p, u32 n);

static inline void func_020d2078_name(UnkSeg_020d2078 *seg, void *file) {
    u8 *name = *(u8 **)((u8 *)file + 8);
    int i;
    for (i = 0; i < 3 && (s8)name[i] != 0; i++) {
    }
    func_020d5208(name, seg->name, i);
    seg->nameLen = i;
    seg->arc = name;
}

BOOL func_020d2078(void *file, u8 *buf, u32 len) {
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
        if (!(func_020c9594()->f12 & 2)) {
            data_02113c50 = data_02102864;
        } else {
            data_02113c50 = data_0210287c;
        }
    }
    if (len >= 0x164) {
        own = FALSE;
        seg = NULL;
        auth = NULL;
        p = buf + 0x160;
        rest = len - 0x160;
        if (file != NULL) {
            base = func_020cb410(file);
            if (func_020cb45c(file, buf, 0x160) < 0x160) {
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
            func_020cb280(file);
            if (!func_020cb318(file, func_020cabbc(data_02113c54, 3), 0, romSize + 0x88, (u32)-1)) {
                return FALSE;
            }
            base = func_020cb410(file);
            func_020d5208(hdr, buf, 0x160);
            *(u32 *)(buf + 0x60) |= 0x00406000;
        }
        if (rest >= 0x88) {
            if (own) {
                func_020d5208(func_020ca4a4(), p, 0x88);
            } else {
                func_020cb444(file, base + romSize, 0);
                func_020cb45c(file, p, 0x88);
            }
            p += 0x88;
            rest -= 0x88;
        } else {
            rest = 0;
        }
        if (rest >= 0x70) {
            seg = (UnkSeg_020d2078 *)p;
            func_020d4524(seg);
            rest -= 0x70;
            p += 0x70;
            func_020d4530(seg, 0, 0x160, buf, 3);
            func_020d2078_name(seg, file);
        } else {
            rest = 0;
        }
        if (rest >= 0x10) {
            auth = (UnkAuth_020d2078 *)p;
            auth->f0 = 0;
            auth->arm9 = *(u32 *)(buf + 0x20) + (base + func_020cc480(file));
            auth->arm7 = *(u32 *)(buf + 0x30) + (base + func_020cc480(file));
            p += 0x10;
            rest -= 0x10;
        } else {
            rest = 0;
        }
        if (rest >= *(u32 *)(buf + 0x2c) + *(u32 *)(buf + 0x3c)) {
            u32 top = func_020cc480(file);
            u32 size = *(u32 *)(buf + 0x2c);
            u8 *dst = p;
            u32 ofs = auth->arm9 - top;
            if (own && ofs < 0x8000) {
                u32 d = 0x8000 - ofs;
                size -= d;
                dst = p + d;
                ofs = 0x8000;
            }
            func_020cb444(file, ofs, 0);
            func_020cb45c(file, dst, size);
            func_020d4530(seg, auth->arm9, *(u32 *)(buf + 0x2c), p, 3);
            size = *(u32 *)(buf + 0x2c);
            func_020cb444(file, auth->arm7 - top, 0);
            func_020cb45c(file, p + size, *(u32 *)(buf + 0x3c));
            func_020d4530(seg, auth->arm7, *(u32 *)(buf + 0x3c), p + size, 3);
            ret = TRUE;
        } else if (rest >= 0xcc00) {
            u32 top = func_020cc480(file);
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
            func_020cb444(file, ofs, 0);
            func_020cb45c(file, dst, size);
            func_020d4530(seg, addr, 0x4400, p, 3);
            func_020cb444(file, addr + 0x4400 - top, 0);
            func_020cb45c(file, p + 0x4400, 0x4400);
            func_020d4530(seg, addr + 0x4400, 0x4400, p + 0x4400, 2);
            func_020cb444(file, addr + 0x8800 - top, 0);
            func_020cb45c(file, p + 0x8800, 0x4400);
            func_020d4530(seg, addr + 0x8800, 0x4400, p + 0x8800, 2);
            ret = TRUE;
        }
        func_020cb444(file, base, 0);
        if (own) {
            func_020cb3b8(&f);
            if (ret) {
                UnkRange_020d2078 *r;
                r = data_02113c50;
                q.base = *(u32 *)(buf + 0x20);
                q.f4 = *(u32 *)(buf + 0x28) - *(u32 *)(buf + 0x20);
                q.f8 = (u32)seg->f48 - *(u32 *)(buf + 0x20);
                q.len = len;
                func_020d2428(&q, 0x4000, 0x8000, TRUE);
                for (; ((u32 *)r)[1] != 0; r++) {
                    func_020d2428(&q, r->addr, r->addr + r->len, FALSE);
                }
                {
                    u8 *d = seg->f48;
                    u32 off = (u32)AutoloadCallback - *(u32 *)(buf + 0x28);
                    *(u32 *)(d + off) = 0xe12fff1e;
                }
            }
        }
        if (ret) {
            func_020d752c(buf, len);
        }
    }
    return ret;
}

#pragma thumb reset
