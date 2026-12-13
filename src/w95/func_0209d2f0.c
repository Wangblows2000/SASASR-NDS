#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d2f0;

void func_0209c9a8(s32 id);
void func_0209c9d8(s32 id);
void func_0209ca7c(UnkBn_0209d2f0 *a);
s32 func_0209ca08(const u32 *a, u32 alen, const u32 *b, u32 blen);
BOOL func_0209cd8c(UnkBn_0209d2f0 *a, UnkBn_0209d2f0 *m, UnkBn_0209d2f0 *q, UnkBn_0209d2f0 *r);
BOOL func_0209d17c(UnkBn_0209d2f0 *a, UnkBn_0209d2f0 *m, UnkBn_0209d2f0 *out);
BOOL func_0209d604(UnkBn_0209d2f0 *a, UnkBn_0209d2f0 *b, UnkBn_0209d2f0 *m, u32 n0, UnkBn_0209d2f0 *out);
BOOL func_0209d7d8(UnkBn_0209d2f0 *m, u32 *out);
void func_020e1294(void *dst, const void *src, u32 n);

BOOL func_0209d2f0(const UnkBn_0209d2f0 *base, const UnkBn_0209d2f0 *exp, const UnkBn_0209d2f0 *mod, UnkBn_0209d2f0 *out) {
    s32 nbits;
    u32 i1;
    s32 i;
    func_0209c9a8(8);
    {
        UnkBn_0209d2f0 r = {0};
        UnkBn_0209d2f0 rm = {0};
        UnkBn_0209d2f0 rr = {0};
        UnkBn_0209d2f0 one = {0};
        UnkBn_0209d2f0 am = {0};
        UnkBn_0209d2f0 a;
        UnkBn_0209d2f0 e;
        UnkBn_0209d2f0 m;
        u32 n0;

        func_020e1294(&a, base, sizeof(a));
        func_020e1294(&e, exp, sizeof(e));
        func_020e1294(&m, mod, sizeof(m));
        func_0209ca7c(&a);
        func_0209ca7c(&e);
        func_0209ca7c(&m);
        if (m.len == 0) {
            out->len = 0;
            func_0209c9d8(8);
            return FALSE;
        }
        if (m.len == 1 && m.d[0] == 1) {
            out->len = 0;
            out->d[0] = 0;
            func_0209c9d8(8);
            return TRUE;
        }
        if (e.len == 0) {
            out->len = 1;
            out->d[0] = 1;
            func_0209c9d8(8);
            return TRUE;
        }
        if (!(m.d[0] & 1)) {
            out->len = 0;
            out->d[0] = 0;
            func_0209c9d8(8);
            return FALSE;
        }
        if (func_0209ca08(a.d, a.len, m.d, m.len) != -1) {
            func_0209cd8c(&a, &m, NULL, &a);
        }
        if (a.len == 0) {
            out->len = 0;
            out->d[0] = 0;
            func_0209c9d8(8);
            return TRUE;
        }
        i1 = e.len - 1;
        nbits = 32;
        if (!(e.d[i1] & 0x80000000)) {
            do {
                nbits--;
            } while (!(((u32 *)&e)[i1 + 1] & (1 << (nbits - 1))));
        }
        nbits += i1 << 5;
        __builtin__clear(&r, sizeof(r));
        r.len = m.len + 1;
        if (r.len > 0x40) {
            return FALSE;
        }
        r.d[(u32)(r.len - 1)] = 1;
        func_0209d7d8(&m, &n0);
        if (!func_0209cd8c(&r, &m, NULL, &rm)) {
            func_0209c9d8(8);
            return FALSE;
        }
        if (!func_0209d17c(&rm, &m, &rr)) {
            func_0209c9d8(8);
            return FALSE;
        }
        if (!func_0209d604(&a, &rr, &m, n0, &am)) {
            func_0209c9d8(8);
            return FALSE;
        }
        func_020e1294(out, &rm, sizeof(rm));
        for (i = nbits - 1; i >= 0; i--) {
            func_0209d604(out, out, &m, n0, out);
            if ((1 << (i & 0x1f)) == (e.d[(u32)i >> 5] & (1 << (i & 0x1f)))) {
                func_0209d604(out, &am, &m, n0, out);
            }
        }
        one.len = 1;
        one.d[0] = 1;
        func_0209d604(out, &one, &m, n0, out);
    }
    func_0209c9d8(8);
    return TRUE;
}

#pragma thumb reset
