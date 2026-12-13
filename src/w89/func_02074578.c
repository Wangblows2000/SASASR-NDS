#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0xef];
    u8 flags;
    u8 info[0xe];
    u16 crc;
} UnkBlk_02074578;

typedef struct {
    UnkBlk_02074578 blk[4];
    u8 pad400[0x100];
    u8 table[0x200];
} UnkSave_02074578;

void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5040(u32 val, void *dst, u32 len);
void func_020d0b5c(void *table, u32 poly);
u16 func_020d0c24(void *table, const void *data, u32 n);
BOOL func_02073f38(UnkSave_02074578 *p);
BOOL func_02073f64(UnkSave_02074578 *p);
BOOL func_020747b0(UnkBlk_02074578 *b);
void func_02073ff0(u8 *info);
void func_02074854(UnkSave_02074578 *p);
BOOL func_02073fac(UnkSave_02074578 *p);
void func_020748a8(UnkSave_02074578 *p, s32 n);

s32 func_02074578(UnkSave_02074578 *p) {
    BOOL ok[4];
    s32 i = 0;
    BOOL changed;
    u16 c;

    func_020d5174(p, 0, sizeof(UnkSave_02074578));
    if (!func_02073f38(p)) {
        return -10001;
    }
    func_020d0b5c(p->table, 0xa001);
    if (!func_02073f64(p)) {
        return -10001;
    }
    func_020d5174(ok, i, sizeof(ok));
    for (i = 0; i < 3; i++) {
        c = func_020d0c24(p->table, &p->blk[i], 0xfe);
        if (c == p->blk[i].crc && func_020747b0(&p->blk[i])) {
            ok[i] = TRUE;
        }
    }
    c = func_020d0c24(p->table, &p->blk[3], 0xfe);
    if (c == p->blk[3].crc) {
        ok[3] = TRUE;
    }
    if (ok[0] && ok[1] && ok[2] && ok[3]) {
        func_02073ff0(p->blk[0].info);
        return 0;
    }
    if (!ok[0] && !ok[1] && !ok[2] && !ok[3]) {
        func_02074854(p);
        if (func_02073fac(p)) {
            return 0;
        }
        return -10000;
    }
    if ((!ok[0] || !ok[1]) && (!ok[2] || !ok[3])) {
        func_02074854(p);
        if (func_02073fac(p)) {
            return 0;
        }
        return -10000;
    }
    if (!ok[0] && !ok[1]) {
        func_02074854(p);
        if (func_02073fac(p)) {
            return -10003;
        }
        return -10000;
    }
    if (!ok[0]) {
        func_020748a8(p, 0);
        func_020d5208(p->blk[1].info, p->blk[0].info, 0xe);
        p->blk[0].flags = p->blk[1].flags;
    } else if (!ok[1]) {
        func_020748a8(p, 1);
        func_020d5208(p->blk[0].info, p->blk[1].info, 0xe);
        p->blk[1].flags = p->blk[0].flags;
    }
    func_02073ff0(p->blk[0].info);
    if (!ok[2]) {
        func_020748a8(p, 2);
    }
    if (!ok[3]) {
        func_020d5040(0, &p->blk[3], 0x100);
    }
    changed = FALSE;
    for (i = 0; i < 3; i++) {
        if (!ok[i] && (p->blk[0].flags & (1 << i))) {
            p->blk[0].flags &= (u8)~(1 << i);
            p->blk[1].flags = p->blk[0].flags;
            changed = TRUE;
        }
    }
    if (!func_02073fac(p)) {
        return -10000;
    }
    return changed ? -10002 : 0;
}

#pragma thumb reset
