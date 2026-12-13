#include <nitro/types.h>

typedef struct {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
    void (*free)(void *ctx, void *p);
} UnkAlloc_020dde40;

typedef struct {
    u8 _0[8];
    void *work;          /* 0x08 */
    void *cb;            /* 0x0c */
    u8 _10[0x470 - 0x10];
    UnkAlloc_020dde40 *allocator;  /* 0x470 */
} UnkObj_020dde40;

typedef struct {
    u8 _0[4];
    void *self;          /* 0x04 */
    void *fn8;           /* 0x08 */
    void *fnc;           /* 0x0c */
    u8 file[0x58 - 0x10];
    u8 q[0x74 - 0x58];
    u8 buf[0x2060];
    u8 mtx[0x20];        /* 0x20d4 */
    u8 cv[4];            /* 0x20f4 */
    u8 thread[0x10c0];   /* 0x20f8 */
} UnkWork_020dde40;

s32 func_020cc480(const char *path);
s32 func_020cb410(const char *path);
void func_020cb280(void *file);
BOOL func_020cc65c(void *file, u32 a, u32 b);
void func_020d86f4(void);
void func_020d5f74(void *q, u32 n, void *buf, u32 size);
BOOL func_020dd554(UnkObj_020dde40 *o, void *arg, u32 a, u32 b);
void func_020d7118(void *a, void *b, u32 n);
void func_020d6b04(void *t, void (*fn)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void func_020d6da8(void *t);
void func_020ddd50(void);
void func_020dddbc(void);
void func_020dddf4(void);
void func_020dddc4(void *arg);

#pragma thumb on
BOOL func_020dde40(UnkObj_020dde40 *o, const char *path, BOOL flag) {
    BOOL ret = FALSE;
    UnkWork_020dde40 *w;
    u32 len;
    u32 arg;

    w = o->allocator->alloc(o->allocator->ctx, sizeof(UnkWork_020dde40), 0x20);
    if (w != NULL) {
        len = path ? func_020cc480(path) + func_020cb410(path) : 0;
        arg = (path != NULL && !flag) ? len : 0;
        len = (path != NULL) ? len : 0;
        func_020cb280(w->file);
        if (!func_020cc65c(w->file, 0, 0x7fffffff)) {
            func_020d86f4();
        }
        w->self = w;
        w->fn8 = (void *)func_020ddd50;
        w->fnc = (void *)func_020dddbc;
        func_020d5f74(w->q, 0x400, w->buf, sizeof(w->buf));
        if (func_020dd554(o, &w->self, arg, len)) {
            o->work = w;
            o->cb = (void *)func_020dddf4;
            func_020d7118(w->mtx, w->cv, 1);
            ret = TRUE;
            func_020d6b04(w->thread, func_020dddc4, w, (u8 *)w + sizeof(UnkWork_020dde40), 0x1000, 15);
            func_020d6da8(w->thread);
        } else {
            o->allocator->free(o->allocator->ctx, w);
        }
    }
    return ret;
}
#pragma thumb reset
