#ifndef W39_DWCCTX_H
#define W39_DWCCTX_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* data_02121b7c: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */
typedef struct {
    u8 pad0[0x12d4];
    u32 f12d4;
    u16 f12d8;
    u16 f12da;
    u8 f12dc;
    u8 f12dd;
    u8 state;
    u8 f12df;
} W39Ctx;

typedef struct {
    u32 f0;
    W39Ctx *ctx;
} W39CtxHolder;

extern W39CtxHolder data_02121b7c;

int func_020d83fc(void);
void func_020d8410(int en);

#ifdef __cplusplus
}
#endif

#endif
