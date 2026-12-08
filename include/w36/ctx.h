#ifndef W36_CTX_H
#define W36_CTX_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 0x20-byte record keyed by id (table at ctx+0x5c8) */
typedef struct {
    s32 id;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
} W36Rec;

typedef struct {
    void *tab;
    s32 count;
} W36RecTab;

typedef struct {
    u8 *ctx;
} W36Obj;

#define W36_RECTAB(o) ((W36RecTab *)((o)->ctx + 0x5c8))

void func_0209c578(int a, int b, int c, const char *fmt, ...);
void func_0209c69c(void *p);
void *func_0209c67c(u32 size);
void *func_0209b238(void *tab, void *key);
void func_0209b1b0(void *tab, void *rec);
void func_0209b1f4(void *tab, void *rec);
BOOL func_020a9d04(W36Obj *o, s32 id, void **out);

#ifdef __cplusplus
}
#endif
#endif
