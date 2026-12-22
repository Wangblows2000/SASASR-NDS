#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
    u16 *fc;
} UnkRes_0203fae4;

typedef struct {
    u16 h0;
    u8 pad2[2];
    u16 *f4;
} UnkTab_0203fae4;

typedef struct {
    u8 pad0[0x10];
    UnkRes_0203fae4 *f10;
    UnkTab_0203fae4 *f14;
    u8 f18[0x34];
    u8 f4c;
    u8 pad4d[3];
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5c;
} UnkStruct_0203fae4;

extern u32 data_02117604;
extern u32 data_02117608;
extern u32 data_0211760c;
extern u32 data_02117610;

u32 func_0203fe08(u32 *mask, u32 n);
u32 func_0203fe14(u32 *mask, u32 n, u32 allow);
void func_020c1acc(void *p);
void func_020c1ae0(void *p, u16 a, u16 b);
void func_020cef10(u8 *src, u32 off, u32 size);
void func_020cef50(u8 *src, u32 off, u32 size);
void func_020cee90(u8 *src, u32 off, u32 size);
void func_020ceed0(u8 *src, u32 off, u32 size);

void func_0203fae4(UnkStruct_0203fae4 *p) {
    u32 *m1;
    u32 mbit;
    u32 *m2;
    u32 blk2;
    u32 n;
    u32 allow;
    u32 mask;
    u16 *data;
    UnkTab_0203fae4 *t2;
    u32 i;
    u32 bit;
    u32 idx;
    u8 *dst;
    u32 off;
    UnkRes_0203fae4 *res2;
    u16 *list;
    u16 v;
    UnkTab_0203fae4 *t;
    s32 fmt;
    UnkRes_0203fae4 *res;
    u32 k;
    u32 j;
    u32 blk;

    m1 = NULL;
    m2 = NULL;
    allow = 0;
    p->f58 = 0;
    p->f5c = 0;
    list = NULL;
    res = p->f10;
    blk = (res->f0 == 3) ? 0x20 : 0x200;
    fmt = res->f0;
    t = p->f14;
    if (t == NULL) {
        n = (res->f8 + blk - 1) / blk;
    } else {
        n = t->h0;
    }
    mask = (1 << n) - 1;
    if (t == NULL && res->f4 == 0 && (p->f54 & 2)) {
        n = 0;
        data = res->fc;
        mask = 0;
        for (i = 0; i < 0x100; i += 0x10) {
            v = data[i];
            j = i + 1;
            if (fmt == 3 || i == 0) {
                v = data[i + 1];
                j++;
            }
            for (; j < i + 0x10; j++) {
                if (v != data[j]) {
                    mask |= 1 << (i >> 4);
                    n++;
                    break;
                }
            }
        }
    }
    if (res->f4 == 0) {
        if (p->f54 == 1) {
            switch (p->f50 & 3) {
            case 1:
                m1 = &data_0211760c;
                break;
            case 2:
                m1 = &data_02117608;
                break;
            case 3:
                m1 = &data_0211760c;
                m2 = &data_02117608;
                break;
            }
        }
        if (p->f54 == 2) {
            switch (p->f50 & 3) {
            case 1:
                m1 = &data_02117604;
                break;
            case 2:
                m1 = &data_02117610;
                break;
            case 3:
                m1 = &data_02117604;
                m2 = &data_02117610;
                break;
            }
        }
    }
    if (m2 != NULL) {
        allow = *m1 & *m2;
    }
    if (allow == 0) {
        p->f58 = func_0203fe08(m1, n);
        if (m2 != NULL) {
            p->f5c = func_0203fe08(m2, n);
        }
    } else {
        p->f58 = func_0203fe14(m1, n, allow);
        if (m2 != NULL) {
            p->f5c = func_0203fe14(m2, n, allow);
        }
    }

    bit = 1;
    res2 = p->f10;
    off = 0;
    t2 = p->f14;
    idx = 0;
    mbit = 1;
    dst = (u8 *)res2->fc;
    if (t2 != NULL) {
        list = t2->f4;
    }
    blk2 = (res2->f0 == 3) ? 0x20 : 0x200;
    if (t2 == NULL && res2->f4 == 0 && (p->f54 & 2)) {
        blk2 = 0x20;
    }
    func_020c1acc(p->f18);
    p->f4c = 0;
    for (k = 0; k < 0x10; k++) {
        if (p->f58 & bit) {
            while (!(mask & mbit)) {
                dst += 0x20;
                idx++;
                mbit <<= 1;
            }
            mbit <<= 1;
            if (list != NULL) {
                idx = *list;
                list++;
            }
            if (idx != k) {
                if (idx != k) {
                    p->f4c = 1;
                }
                func_020c1ae0(p->f18, idx, k);
            }
            if (p->f10->f4 == 0) {
                if (p->f54 & 1) {
                    if (p->f50 & 1) {
                        func_020cef10(dst, off, blk2);
                    }
                    if (p->f50 & 2) {
                        func_020cef50(dst, off, blk2);
                    }
                }
                if (p->f54 & 2) {
                    if (p->f50 & 1) {
                        func_020cee90(dst, off, blk2);
                    }
                    if (p->f50 & 2) {
                        func_020ceed0(dst, off, blk2);
                    }
                }
            }
            idx++;
            dst += blk2;
        }
        off += blk2;
        bit <<= 1;
    }
}

#pragma thumb reset
