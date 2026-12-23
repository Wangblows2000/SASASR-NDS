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

extern UnkStruct_02129460 sRomArchive_fs_overlay;
void MI_CpuFill8(void *dst, int v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 MATHi_SetOverlayTableMode(s32 v);
void MATH_CalcHMACSHA1(u32 *out, const void *data, u32 len, void *ctx, u32 ctxlen);

BOOL FSi_CompareDigest(const u32 *digest, const void *data, u32 len, BOOL lock) {
    u32 hash[5];
    u8 ctx[0x40];
    s32 old = 0;
    u32 i;
    MI_CpuFill8(hash, 0, sizeof(hash));
    MI_CpuCopy8(sRomArchive_fs_overlay.e, ctx, sRomArchive_fs_overlay.f);
    if (lock) {
        old = MATHi_SetOverlayTableMode(1);
    }
    MATH_CalcHMACSHA1(hash, data, len, ctx, sRomArchive_fs_overlay.f);
    if (lock) {
        MATHi_SetOverlayTableMode(old);
    }
    for (i = 0; i < sizeof(hash); i += 4) {
        if (*(u32 *)((u8 *)hash + i) != *(u32 *)((u8 *)digest + i)) {
            break;
        }
    }
    return i == sizeof(hash);
}

#pragma thumb reset
