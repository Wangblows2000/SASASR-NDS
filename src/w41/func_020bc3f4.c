#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

void func_020bb46c(void);
void func_020bb410(void);
void func_020bb42c(s32 lport, s32 rport, u32 ip);
u32 func_020bc0f4(s32 renew);
s32 func_020bc184(u32 xid, s32 n);
void func_020bb4a0(void);

BOOL func_020bc3f4(u32 *out, s32 mode) {
    s32 r;
    s32 i;
    u32 t;
    func_020bb46c();
    func_020bb410();
    if (mode == 1) {
        func_020bb42c(0x44, 0x43, data_02121dd8.server);
    } else {
        func_020bb42c(0x44, 0x43, (u32)-1);
    }
    for (i = 0; i < 5; i++) {
        r = func_020bc184(func_020bc0f4(mode), i);
        if (r != 0 && r != 1) break;
    }
    func_020bb4a0();
    if (r == 2) {
        *out = data_02121dd8.lease >> 1;
        data_02121dd8.renew = data_02121dd8.lease * 3 >> 3;
        return TRUE;
    }
    t = data_02121dd8.renew >> 1;
    data_02121dd8.renew = t;
    *out = t;
    switch (mode) {
    case 1:
        if (t < 0x3c) {
            *out = 1;
            data_02121dd8.renew = data_02121dd8.lease >> 3;
        }
        break;
    case 2:
        if (t < 0x3c) *out = 1;
        break;
    }
    return FALSE;
}

#pragma thumb reset
