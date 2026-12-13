#include <nitro/types.h>
#include <w71/fs.h>

#pragma thumb on

typedef struct UnkTbl_020cc34c {
    u32 f0;
    u32 fatTop;   /* 0x04 */
    u32 fatSize;  /* 0x08 */
    u32 fntTop;   /* 0x0c */
    u32 fntSize;  /* 0x10 */
    u32 f14;
    u32 f18;
    void *buf;    /* 0x1c */
} UnkTbl_020cc34c;

typedef struct UnkArc_020cc34c {
    u8 pad0[0x14];
    u32 flags;              /* 0x14 */
    u8 pad18[8];
    UnkTbl_020cc34c *tbl;   /* 0x20 */
} UnkArc_020cc34c;

BOOL func_020cc470(UnkArc_020cc34c *arc);
void func_020cc410(UnkArc_020cc34c *arc);
void func_020cb280(W71File *f);
BOOL func_020cb318(W71File *f, UnkArc_020cc34c *arc, u32 top, u32 bottom, u32 id);
s32 func_020cb45c(W71File *f, void *dst, u32 len);
void func_020d5174(void *dst, u32 val, u32 len);
void func_020cb3b8(W71File *f);

static inline void Align(u32 *p) {
    *p += 32 + 31;
    *p &= ~31;
}

u32 func_020cc34c(UnkArc_020cc34c *arc, void *buf, u32 size) {
    W71File file;
    u32 need;
    UnkTbl_020cc34c *t;

    if (buf && func_020cc470(arc)) {
        func_020cc410(arc);
    }
    t = arc->tbl;
    need = t->fatSize + t->fntSize;
    Align(&need);
    if (need <= size) {
        u8 *p = (u8 *)(((u32)buf + 31) & ~31);
        func_020cb280(&file);
        if (func_020cb318(&file, arc, t->fatTop, t->fatTop + t->fatSize, (u32)-1)) {
            if (func_020cb45c(&file, p, t->fatSize) < 0) {
                func_020d5174(p, 0, t->fatSize);
            }
            func_020cb3b8(&file);
        }
        t->fatTop = (u32)p;
        p += t->fatSize;
        if (func_020cb318(&file, arc, t->fntTop, t->fntTop + t->fntSize, (u32)-1)) {
            if (func_020cb45c(&file, p, t->fntSize) < 0) {
                func_020d5174(p, 0, t->fntSize);
            }
            func_020cb3b8(&file);
        }
        t->fntTop = (u32)p;
        t->buf = buf;
        arc->flags |= 4;
    }
    return need;
}

#pragma thumb reset
