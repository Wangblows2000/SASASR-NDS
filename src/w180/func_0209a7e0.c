#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

W33Conn *func_0209a7f8(u8 aid);
u64 func_020d7dd8(void);

void func_0209a7e0(u8 aid) {
    u64 t = func_020d7dd8();
    *(u64 *)func_0209a7f8(aid)->time2 = t;
}

#pragma thumb reset
