#ifndef W36_GS_H
#define W36_GS_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} W36GsEnt;

typedef struct {
    u8 pad0[0xc];
    void *vars;
    u8 pad10[0x20 - 0x10];
    void *names;
} W36GsCtx;

typedef struct {
    u8 pad0[0xc];
    W36GsCtx *ctx;
    u8 pad10[0x14 - 0x10];
    void *list;
    u8 pad18[0x20 - 0x18];
    s32 sel;
} W36GsState;

extern W36GsState data_02121050;
extern char data_02111668[];

s32 func_0209ae5c(void *q);
void *func_0209ae60(void *q, s32 idx);
char *func_020ac43c(const char *s, const char *key);
int func_020e49ac(const char *s);
char *func_020e3a28(const char *s, const char *sub);
s32 func_020ac4b0(s32 a, s32 b, s32 c);
void func_020ac7c8(s32 idx, s32 a, s32 b, const char *s, s32 c);

#ifdef __cplusplus
}
#endif
#endif
