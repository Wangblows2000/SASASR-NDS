#ifndef W32_CTX_H
#define W32_CTX_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef void (*W32Cb)(s32, s32, s32, s32, s32, u32);

typedef struct W32Ctx {
    u8 pad0[0x24];
    s32 state;      /* 0x24 */
    s32 prevState;  /* 0x28 */
    u8 pad2C[0x54];
    W32Cb cb;       /* 0x80 */
    u32 cbArg;      /* 0x84 */
    u8 pad88[0xc];
    s32 unk94;      /* 0x94 */
    u8 pad98[0x96c - 0x98];
    s32 unk96C;     /* 0x96c */
    u8 pad970[0xb05 - 0x970];
    u8 unkB05;      /* 0xb05 */
} W32Ctx;

typedef struct {
    u32 unk0;
    W32Ctx *p; /* 0x04 */
} W32Root;

extern W32Root sWork_dwc_main;

#ifdef __cplusplus
}
#endif
#endif
