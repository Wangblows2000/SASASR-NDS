#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char key[0x100];
    u32 type;
} UnkSort_020b3584;

typedef struct {
    u32 f0;
    void *list;
    u8 pad8[0x490];
    UnkSort_020b3584 cur;
    UnkSort_020b3584 prev;
    s32 ascending;
} UnkCtx_020b3584;

typedef struct {
    u32 f0;
    UnkCtx_020b3584 *ctx;
} UnkGlobal_020b3584;

extern UnkGlobal_020b3584 data_02121b74;
s32 func_020b33d4(void **pa, void **pb);
s32 func_020b3420(void **pa, void **pb);
s32 func_020b34d4(void **pa, void **pb);
s32 func_020b352c(void **pa, void **pb);
s32 func_020e378c(const char *s);
s32 func_020e3870(const char *a, const char *b);
void func_0209af6c(void *list, s32 (*cmp)(void **, void **));

void func_020b3584(UnkCtx_020b3584 *c, s32 ascending, UnkSort_020b3584 s) {
    s32 (*cmp)(void **, void **);
    switch (s.type) {
    case 0:
        cmp = func_020b33d4;
        break;
    case 1:
        cmp = func_020b3420;
        break;
    case 2:
        cmp = func_020b34d4;
        break;
    case 3:
        cmp = func_020b352c;
        break;
    default:
        cmp = func_020b352c;
        break;
    }
    if (func_020e378c(c->prev.key) == 0) {
        c->prev = s;
    } else if (func_020e3870(s.key, c->cur.key) != 0) {
        c->prev = c->cur;
    }
    c->cur = s;
    c->ascending = ascending;
    data_02121b74.ctx = c;
    func_0209af6c(c->list, cmp);
}

#pragma thumb reset
