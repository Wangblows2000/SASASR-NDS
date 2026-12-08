#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
void func_020abe88(void *p, const char *msg);

typedef struct {
    u8 pad[0x14];
    void *buf;
    s32 ref;
} Item_020a33c8;

BOOL func_020a9d04(void *p, int a1, Item_020a33c8 **out);
void func_0209c69c(void *buf);
BOOL func_020a9f54(Item_020a33c8 *it);
void func_020a9dfc(void *p, Item_020a33c8 *it);

int func_020a33c8(u8 **p, int a1) {
    u8 *o;
    Item_020a33c8 *it;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        func_020abe88(p, data_0210ff5c);
        return 2;
    }
    if (!func_020a9d04(p, a1, &it))
        return 0;
    it->ref--;
    if (*(u32 *)(o + 0x100) == 0 && it->ref <= 0) {
        func_0209c69c(it->buf);
        it->buf = 0;
        if (func_020a9f54(it))
            func_020a9dfc(p, it);
    }
    return 0;
}

#pragma thumb reset
