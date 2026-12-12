#include <nitro/types.h>

#pragma thumb on

void func_0209c9a8(s32 id);
void func_0209c9d8(s32 id);
void func_020e1294(void *dst, const void *src, u32 n);

typedef struct UnkStruct_0209cc64 {
    u32 len;
    u32 d[64];
} UnkStruct_0209cc64;

BOOL func_0209cc64(const u32 *a, u32 alen, const u32 *b, u32 blen, u32 *out, u32 *outLen, u32 outMax) {
    UnkStruct_0209cc64 t = {0};
    u32 i;
    u32 j;
    u32 k;
    u64 p;
    i = 0;
    *outLen = 0;
    func_0209c9a8(0);
    for (; i < blen; i++) {
        if (b[i] == 0) {
            continue;
        }
        for (j = 0; j < alen; j++) {
            p = (u64)a[j] * (u64)b[i];
            k = i + j;
            if (k >= outMax) {
                func_0209c9d8(0);
                return FALSE;
            }
            while (p != 0) {
                p += t.d[k];
                t.d[k] = (u32)p;
                k++;
                p >>= 32;
                if (k > outMax || (k == outMax && p != 0)) {
                    func_0209c9d8(0);
                    return FALSE;
                }
            }
            if (k > t.len) {
                t.len = k;
            }
        }
    }
    while ((k = t.len) != 0 && t.d[k - 1] == 0) {
        t.len--;
    }
    *outLen = k;
    func_020e1294(out, t.d, k * 4);
    func_0209c9d8(0);
    return TRUE;
}

#pragma thumb reset
