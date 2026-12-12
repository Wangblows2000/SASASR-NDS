#include <nitro/types.h>

#pragma thumb on

typedef struct Node_020a3f4c {
    u8 pad0[0x1c];
    s32 f1c;
    struct Node_020a3f4c *next;
} Node_020a3f4c;

int func_020a6ea8(u8 **p);
void func_0209c1d4(u32 ms);
BOOL func_020a8c48(u8 **p, Node_020a3f4c **out, s32 a);
int func_020a3c08(u8 **p);
int func_020a94dc(u8 **p);
int func_020ab950(u8 **p);
void func_020a8938(u8 **p, Node_020a3f4c *n);
void func_020a8c10(u8 **p, Node_020a3f4c *n);
int func_020a5fdc(u8 **p, BOOL block);
void func_020a6fd0(u8 **p, s32 a);
int func_020a3a3c(u8 **p);

int func_020a3f4c(u8 **p, BOOL block) {
    Node_020a3f4c *n;
    s32 *st;
    u8 *o;
    int rc;
    BOOL wait;
    s32 s;
    int r;
    o = *p;
    rc = 0;
    if (*(s32 *)(o + 0x1f4) == 1) {
        st = (s32 *)(o + 0x1f4);
        do {
            rc = func_020a6ea8(p);
            if (rc == 0 && block && *st == 1)
                wait = TRUE;
            else
                wait = FALSE;
            if (wait)
                func_0209c1d4(10);
        } while (wait);
        if (rc != 0 && func_020a8c48(p, &n, 1))
            n->f1c = 4;
    }
    s = *(s32 *)(o + 0x1f4);
    if (s == 3 || s == 2 || s == 5) {
        if (rc == 0)
            rc = func_020a3c08(p);
        if (rc == 0)
            rc = func_020a94dc(p);
    }
    if (rc == 0)
        rc = func_020ab950(p);
    for (n = *(Node_020a3f4c **)(o + 0x5c4); n != 0;) {
        if (n->f1c != 0) {
            Node_020a3f4c *t;
            func_020a8938(p, n);
            t = n;
            n = n->next;
            func_020a8c10(p, t);
        } else {
            n = n->next;
        }
    }
    r = func_020a5fdc(p, block);
    if (r != 0)
        return r;
    if (*(s32 *)(o + 0x5bc) != 0) {
        func_020a6fd0(p, 0);
        func_020a3a3c(p);
    }
    return rc;
}

#pragma thumb reset
