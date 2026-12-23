#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *f8;
    void *fc;
    void *f10;
} A_020a5e7c;

typedef struct {
    u8 pad0[0x38];
    s32 n;
    void **a;
    void **b;
} B_020a5e7c;

typedef struct {
    u8 pad0[4];
    s32 n;
    void **a;
} C_020a5e7c;

typedef struct {
    u8 pad0[4];
    void **a;
    void **b;
    s32 n;
} D_020a5e7c;

typedef struct {
    void (*cb)(u8 **p, void *data, s32 arg);
    s32 arg;
    void *data;
    s32 type;
} Msg_020a5e7c;

void gsifree(void *p);
int gpiDeleteBuddy(u8 **p, u32 a1, s32 mode);

void gpiCallCallback(u8 **p, Msg_020a5e7c *m) {
    s32 t;
    s32 i;
    m->cb(p, m->data, m->arg);
    t = m->type;
    if (t == 2) {
        gsifree(((A_020a5e7c *)m->data)->f8);
        ((A_020a5e7c *)m->data)->f8 = 0;
    } else if (t == 0xb) {
        gsifree(((A_020a5e7c *)m->data)->f8);
        ((A_020a5e7c *)m->data)->f8 = 0;
    } else if (t == 3) {
        B_020a5e7c *q = m->data;
        for (i = 0; i < q->n; i++) {
            gsifree(q->a[i]);
            q->a[i] = 0;
            gsifree(q->b[i]);
            q->b[i] = 0;
        }
        gsifree(q->a);
        q->a = 0;
        gsifree(q->b);
        q->b = 0;
    } else if (t == 4) {
        A_020a5e7c *q = m->data;
        gsifree(q->fc);
        q->fc = 0;
    } else if (t == 7) {
        A_020a5e7c *q = m->data;
        if (q->f10 != 0) {
            gsifree(q->f10);
            q->f10 = 0;
        }
    } else if (t == 8) {
        A_020a5e7c *q = m->data;
        if (q->f8 != 0) {
            gsifree(q->f8);
            q->f8 = 0;
        }
    } else if (t == 9) {
        s32 j;
        C_020a5e7c *q = m->data;
        for (j = 0; j < q->n; j++) {
            gsifree(q->a[j]);
            q->a[j] = 0;
        }
        gsifree(q->a);
        q->a = 0;
    } else if (t == 0xc) {
        gpiDeleteBuddy(p, *(u32 *)m->data, 0);
    } else if (t == 0xd) {
        A_020a5e7c *q = m->data;
        if (q->f8 != 0) {
            gsifree(q->f8);
            q->f8 = 0;
        }
    } else if (t == 0xe) {
        D_020a5e7c *q = m->data;
        if (q->n != 0) {
            for (i = 0; i < q->n; i++) {
                gsifree(q->a[i]);
                q->a[i] = 0;
                gsifree(q->b[i]);
                q->b[i] = 0;
            }
            gsifree(q->a);
            q->a = 0;
            gsifree(q->b);
            q->b = 0;
        }
    }
    gsifree(m->data);
    m->data = 0;
    gsifree(m);
}

#pragma thumb reset
