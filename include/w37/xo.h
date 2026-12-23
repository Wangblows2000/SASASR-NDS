#ifndef W37_XO_H
#define W37_XO_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W37Ctx W37Ctx;
typedef struct W37Ctx {
    u8 pad0[0xc];
    s32 unkc;      /* 0x0c */
    u8 pad10[4];
    s32 unk14;     /* 0x14 */
    u8 pad18[4];
    s32 depth;     /* 0x1c */
    u8 pad20[8];
    void *cb28;    /* 0x28 */
    void *cb2c;    /* 0x2c */
    void *cb30;    /* 0x30 */
    void *cb34;    /* 0x34 */
    void *buf;     /* 0x38 */
    s32 bufLen;    /* 0x3c */
} W37Ctx;

void gti2CloseSocket(W37Ctx *);

#ifdef __cplusplus
}
#endif
#endif
