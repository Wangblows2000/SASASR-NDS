#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d8ac;

void *func_020e1294(void *dst, const void *src, u32 n);
BOOL func_0209d84c(UnkBn_0209d8ac *b);

BOOL func_0209d8ac(const UnkBn_0209d8ac *b, u8 *out) {
    UnkBn_0209d8ac tmp;
    func_020e1294(&tmp, b, sizeof(tmp));
    func_0209d84c(&tmp);
    func_020e1294(out, tmp.d, tmp.len * 4);
    return TRUE;
}

#pragma thumb reset
