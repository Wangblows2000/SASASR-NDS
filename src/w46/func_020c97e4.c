#include <nitro/types.h>
#include <w46/card.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6d2c(void *q);
BOOL func_020c9790(void (*task)(UnkCard_02128940 *), BOOL async);

void func_020c97e4(void *arg) {
    UnkCard_02128940 *c = &data_02128940;
    for (;;) {
        u32 en = func_020d83fc();
        for (;;) {
            if (c->flags & 8) {
                break;
            }
            func_020d6d2c(0);
        }
        func_020d8410(en);
        func_020c9790(c->task, FALSE);
    }
}

#pragma thumb reset
