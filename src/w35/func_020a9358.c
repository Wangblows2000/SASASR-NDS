#include <nitro/types.h>

#pragma thumb on

extern char data_02110da0[];
void *func_0209c67c(u32 size);
u32 func_0209c198(void);
void func_0209c578(int a, int b, int c, const char *fmt, ...);

typedef struct { u32 a; u32 b; } Pair_020a9358;

typedef struct Node_020a9358 {
    s32 state;
    u32 f4;
    u32 f8;
    struct Node_020a9358 *next;
    s32 type;
    u32 time;
} Node_020a9358;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u8 pad1[0x44 - 0x14];
    Node_020a9358 *head;
    Node_020a9358 *end;
} Conn_020a9358;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} Ctx_020a9358;

int func_020a5e08(void *p, Pair_020a9358 h, void *ctx, void *it, s32 type);
void func_020a9a44(Conn_020a9358 *c, Node_020a9358 *n);

void func_020a9358(void *p, Conn_020a9358 *c) {
    Node_020a9358 *n = c->head;
    if (c == 0)
        return;
    for (; n != 0 && n != c->end; n = n->next) {
        if (n->state == 2)
            continue;
        if (func_0209c198() <= n->time)
            continue;
        if (n->f8 == 0)
            continue;
        if (n->type == 0x68) {
            Ctx_020a9358 *x = func_0209c67c(0x10);
            Pair_020a9358 h;
            h.a = n->f8;
            h.b = n->f4;
            x->b = 0;
            x->d = 0;
            x->c = 0;
            x->a = c->f10;
            func_020a5e08(p, h, x, 0, 0);
        }
        func_0209c578(1, 4, 8, data_02110da0);
        func_020a9a44(c, n);
    }
}

#pragma thumb reset
