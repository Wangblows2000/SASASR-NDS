#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNum_0209cda8 {
    s32 len;
    u32 d[64];
} UnkNum_0209cda8;

void func_0209c9a8(s32 id);
void func_0209c9d8(s32 id);
s32 func_0209ca08(const u32 *a, u32 alen, const u32 *b, u32 blen);
BOOL func_0209d030(u32 *a, u32 alen, const u32 *b, u32 blen, u32 shift, u32 *qOut);
void func_020e1294(void *dst, const void *src, u32 n);
void func_020e12e0(void *dst, s32 c, u32 n);

BOOL func_0209cda8(const u32 *a, u32 alen, const UnkNum_0209cda8 *m, UnkNum_0209cda8 *q, UnkNum_0209cda8 *r) {
    UnkNum_0209cda8 quo;
    u32 buf[0x80];
    u32 t;
    const u32 *md;
    s32 done;
    u32 shift;
    u32 sz;
    s32 bit;
    u32 mlen;
    s32 off;
    s32 len;
    s32 cmp;
    u32 top;
    u32 i1;

    md = m->d;
    done = 0;
    bit = 0x1f;
    mlen = m->len;
    func_0209c9a8(5);
    __builtin__clear(buf, sizeof(buf));
    if (alen > 0x40 && q != NULL) {
        return FALSE;
    }
    while (alen != 0 && a[alen - 1] == 0) {
        alen--;
    }
    while (mlen != 0 && md[mlen - 1] == 0) {
        mlen--;
    }
    sz = alen * 4;
    func_020e1294(buf, a, sz);
    __builtin__clear(&quo, sizeof(quo));
    if (alen == 0 || mlen == 0) {
        if (q != NULL) {
            q->d[0] = 0;
            q->len = 0;
        }
        if (r != NULL) {
            r->d[0] = 0;
            r->len = 0;
        }
        func_0209c9d8(5);
        if (mlen == 0) {
            return FALSE;
        }
        return TRUE;
    }
    if (func_0209ca08(buf, alen, md, mlen) == -1) {
        if (q != NULL) {
            q->len = 0;
            q->d[0] = 0;
        }
        r->len = alen;
        func_020e1294(r->d, buf, sz);
        func_0209c9d8(5);
        return TRUE;
    }
    i1 = mlen - 1;
    top = md[i1];
    while (!((1 << bit) & top) && bit >= 0) {
        bit--;
    }
    if (bit == -1) {
        func_0209c9d8(5);
        return FALSE;
    }
    shift = bit + (i1 << 5);
    off = alen - mlen;
    len = mlen;
    do {
        cmp = func_0209ca08(buf + (u32)off, len, md, mlen);
        if (cmp == -1) {
            if (off > 0) {
                off--;
                len++;
            } else {
                done = 1;
            }
        } else if (cmp == 0) {
            func_020e12e0(buf + off, 0, len * 4);
            quo.d[off]++;
            if (quo.len < (u32)(off + len)) {
                quo.len = off + len;
            }
            off -= len;
            len = 1;
            if (off < 0) {
                done = 1;
            }
        } else {
            t = 0;
            if (!func_0209d030(buf + (u32)off, len, md, mlen, shift, &t)) {
                func_0209c9d8(5);
                return FALSE;
            }
            quo.d[off] = (s32)t + (s32)quo.d[off];
            if (quo.len < (u32)(off + len)) {
                quo.len = off + len;
            }
            while ((buf + (u32)off)[len - 1] == 0 && len > 1) {
                len--;
            }
            while ((buf + len)[off - 1] == 0 && off > 1) {
                off--;
            }
        }
    } while (!done);
    if (off >= 0) {
        func_020e1294(r->d, buf + off, len * 4);
        r->len = len;
    } else {
        r->d[0] = 0;
        r->len = 0;
    }
    if (q != NULL) {
        func_020e1294(q->d, quo.d, quo.len * 4);
        q->len = quo.len;
    }
    func_0209c9d8(5);
    return TRUE;
}

#pragma thumb reset
