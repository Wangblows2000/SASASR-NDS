#ifndef W63_HCTX_H
#define W63_HCTX_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* context at data_0210e9e4 (layout compatible with src/w31/func_0208e968.c) */
typedef struct UnkCtx_0210e9e4 {
    s32 state;          /* 0x00 */
    u32 unk4;           /* 0x04 */
    s32 unk8;           /* 0x08 */
    u8 pad0c[0x48];
    u32 unk54;          /* 0x54 */
    char *unk58;        /* 0x58 */
    u8 pad5c[4];
    void *unk60;        /* 0x60 */
    s32 unk64;          /* 0x64 */
    u8 *unk68;          /* 0x68 */
    s32 unk6c;          /* 0x6c */
    BOOL (*unk70)(void *, s32);  /* 0x70 */
} UnkCtx_0210e9e4;

extern UnkCtx_0210e9e4 data_0210e9e4;

typedef struct { char s[17]; } UnkHex_0208e52c;
typedef struct { char s[20]; } UnkStr20_0208e52c;

#ifdef __cplusplus
}
#endif
#endif
