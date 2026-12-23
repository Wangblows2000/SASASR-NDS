#ifndef W63_HCTX_H
#define W63_HCTX_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* context at sWork_dwc_gamestats2 (layout compatible with src/w31/DWCi_Gamestats2Process.c) */
typedef struct UnkCtx_0210e9e4 {
    s32 state;          /* 0x00 */
    u32 unk4;           /* 0x04 */
    s32 unk8;           /* 0x08 */
    s32 unkc;           /* 0x0c */
    u8 pad10[0x40];
    u32 unk50;          /* 0x50 */
    void *unk54;        /* 0x54 */
    char *unk58;        /* 0x58 */
    char *unk5c;        /* 0x5c */
    void *unk60;        /* 0x60 */
    s32 unk64;          /* 0x64 */
    u8 *unk68;          /* 0x68 */
    s32 unk6c;          /* 0x6c */
    BOOL (*unk70)(void *, s32);  /* 0x70 */
} UnkCtx_0210e9e4;

extern UnkCtx_0210e9e4 sWork_dwc_gamestats2;

typedef struct { char s[17]; } UnkHex_0208e52c;
typedef struct { char s[20]; } UnkStr20_0208e52c;

#ifdef __cplusplus
}
#endif
#endif
