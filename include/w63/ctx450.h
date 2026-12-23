#ifndef W63_CTX450_H
#define W63_CTX450_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* context pointed to by spLoginControl_dwc_login (w63 view) */
typedef struct { u32 w[3]; } UnkId_w63;

typedef struct {
    u8 pad0[4];
    UnkId_w63 f4;       /* 0x04 */
    u8 pad10[0x10 - 0x10];
    u8 f10[0x14];       /* 0x10 */
    u32 f24;            /* 0x24 */
} UnkSub_w63_02120450;

typedef struct {
    u32 f0;
    s32 f4;                     /* 0x04 */
    u8 pad8[4];
    u32 fc;                     /* 0x0c */
    u32 f10;                    /* 0x10 */
    void (*f14)(u32 a, s32 b, u32 c);  /* 0x14 */
    u32 f18;                    /* 0x18 */
    UnkSub_w63_02120450 *f1c;   /* 0x1c */
    u8 pad20[0x10];
    u32 f30;                    /* 0x30 */
    u8 pad34[8];
    UnkId_w63 f3c;              /* 0x3c */
    u8 pad48[0x248 - 0x48];
    char f248[9];               /* 0x248 */
    char f251[1];               /* 0x251 */
} UnkCtx_w63_02120450;

extern UnkCtx_w63_02120450 *spLoginControl_dwc_login;

#ifdef __cplusplus
}
#endif
#endif
