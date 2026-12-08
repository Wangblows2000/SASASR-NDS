#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *h;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    void *e;
    u32 f;
} UnkStruct_02129460;

extern UnkStruct_02129460 data_02129460;
void func_020d5174(void *dst, int v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020d076c(s32 v);
void func_020d09cc(u32 *out, const void *data, u32 len, void *ctx, u32 ctxlen);

BOOL func_020cb6b4(const u32 *digest, const void *data, u32 len, BOOL lock) {
    u32 hash[5];
    u8 ctx[0x40];
    s32 old = 0;
    u32 i;
    func_020d5174(hash, 0, sizeof(hash));
    func_020d5208(data_02129460.e, ctx, data_02129460.f);
    if (lock) {
        old = func_020d076c(1);
    }
    func_020d09cc(hash, data, len, ctx, data_02129460.f);
    if (lock) {
        func_020d076c(old);
    }
    for (i = 0; i < sizeof(hash); i += 4) {
        if (*(u32 *)((u8 *)hash + i) != *(u32 *)((u8 *)digest + i)) {
            break;
        }
    }
    return i == sizeof(hash);
}

#pragma thumb reset
