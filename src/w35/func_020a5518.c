#include <nitro/types.h>

#pragma thumb on

extern char data_021102dc[];
void func_020abe88(void *p, const char *msg);

typedef struct {
    u32 a;
    u8 pad[0x10];
    void *buf;
    s32 ref;
} Item_020a5518;

BOOL func_020a9d04(void *p, int a1, Item_020a5518 **out);
int func_020a4048(void *p, Item_020a5518 *it);
void func_0209c69c(void *buf);
BOOL func_020a9f54(Item_020a5518 *it);
void func_020a9dfc(void *p, Item_020a5518 *it);

int func_020a5518(u8 **p, int a1) {
    u8 *o = *p;
    Item_020a5518 *it;
    int r;
    if (!func_020a9d04(p, a1, &it)) {
        func_020abe88(p, data_021102dc);
        return 2;
    }
    if (it->buf == 0) {
        func_020abe88(p, data_021102dc);
        return 2;
    }
    r = func_020a4048(p, it);
    if (r != 0)
        return r;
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
