#include <nitro/types.h>

#pragma thumb on

void func_020bb46c(void);
void func_020bb410(void);
void func_020bb42c(s32 lport, s32 rport, u32 ip);
u32 func_020bc06c(void);
s32 func_020bc184(u32 xid, s32 n);
void func_020bb4a0(void);

BOOL func_020bc3b8(void) {
    s32 r;
    s32 i;
    func_020bb46c();
    func_020bb410();
    func_020bb42c(0x44, 0x43, (u32)-1);
    for (i = 0; i < 5; i++) {
        r = func_020bc184(func_020bc06c(), i);
        if (r == 1) break;
    }
    func_020bb4a0();
    return r == 1 ? TRUE : FALSE;
}

#pragma thumb reset
