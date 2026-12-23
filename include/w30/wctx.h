#ifndef W30_WCTX_H
#define W30_WCTX_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* context at sState_mov_wh.ctx (0x0208ad1c sets it) */
typedef struct UnkCtx_02120380 {
    s32 f0;             /* 0x00 */
    u16 f4;             /* 0x04 */
    u8 pad6[0x40 - 6];
    s32 state;          /* 0x40 */
    s32 f44;            /* 0x44 */
    s32 f48;            /* 0x48 */
    s32 f4c;            /* 0x4c */
    u16 f50;            /* 0x50 */
    u16 f52;            /* 0x52 */
    s32 err;            /* 0x54 */
    u32 rand;           /* 0x58 */
    u16 f5c;            /* 0x5c */
    u16 f5e;            /* 0x5e */
    u16 f60;            /* 0x60 */
    u8 pad62[0xf80 - 0x62];
    u8 bssDesc[0xe0];   /* 0xf80 */
    u8 f1060[0x240];    /* 0x1060 */
    s32 f12a0;          /* 0x12a0 */
    s32 f12a4;          /* 0x12a4 */
    u8 pad12a8[0x13a8 - 0x12a8];
    s32 f13a8;          /* 0x13a8 */
    void *(*f13ac)(void *, void *); /* 0x13ac */
    s32 f13b0;          /* 0x13b0 */
    u8 pad13b4[0xc];
    u8 f13c0[1];        /* 0x13c0 */
} UnkCtx_02120380;

typedef struct {
    void (*cb)(u32, const char *, ...);
    UnkCtx_02120380 *ctx;
} UnkGlob_02120380;

extern UnkGlob_02120380 sState_mov_wh;

void DWCi_MOV_WH_ChangeSysState(s32 state);
void DWCi_MOV_WH_SetError(s32 err);

#ifdef __cplusplus
}
#endif
#endif
