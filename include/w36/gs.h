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

extern W36GsState sState_gstats;
extern char data_02111668[];

s32 ArrayLength(void *q);
void *ArrayNth(void *q, s32 idx);
char *value_for_key_safe(const char *s, const char *key);
int atoi(const char *s);
char *strstr(const char *s, const char *sub);
s32 FindRequest(s32 a, s32 b, s32 c);
void CallReqCallback(s32 idx, s32 a, s32 b, const char *s, s32 c);

#ifdef __cplusplus
}
#endif
#endif
