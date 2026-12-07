#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkCb_020430ec)(void *, void *);

void *func_020404b4(void *q);
void func_020404c8(void *q, void *m);

void func_020430ec(u8 *o, void *ctx, UnkCb_020430ec cb)
{
    void *m;
    while ((m = func_020404b4(o + 0x30)) != NULL) {
        if (cb != NULL) {
            cb(ctx, m);
        }
        func_020404c8(o + 0x30, m);
    }
}

#pragma thumb reset
