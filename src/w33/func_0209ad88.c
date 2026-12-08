#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 func_02091a40(void *p);
u8 func_02091814(void);
W33Conn *func_0209a7f8(u8 aid);
u64 func_020d7dd8(void);

void func_0209ad88(void *p) {
    u8 aid = func_02091a40(p);
    u64 t;
    if (aid < 32 && aid != func_02091814()) {
        t = func_020d7dd8();
        *(u64 *)func_0209a7f8(aid)->time2 = t;
    }
}

#pragma thumb reset
