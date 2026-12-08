#include <nitro/types.h>

#pragma thumb on

BOOL func_020740ac(const void *a, const void *b);
void func_020d5208(const void *src, void *dst, u32 n);

BOOL func_0207406c(const void *a, const void *b) {
    u32 va;
    u32 vb;
    if (!func_020740ac(a, b)) {
        return FALSE;
    }
    func_020d5208(a, &va, 4);
    func_020d5208(b, &vb, 4);
    if (va & ~vb) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
