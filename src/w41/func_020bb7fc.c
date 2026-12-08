#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u32 func_020b9d30(u8 *data, u32 n, W41Pcb *c, s32 flags);
void func_020d6df0(void);

u32 func_020bb7fc(u8 *data, u32 len, W41Pcb *c, s32 flag) {
    u32 wnd;
    u32 n;
    u32 last;
    u32 cnt;
    u32 cur;
    if (flag != 0) wnd = 1;
    else wnd = c->f38;
    last = c->f40;
    cnt = last * 2 + 4;
    while (len != 0 && c->type == 4) {
        n = c->mss;
        if (n >= wnd) n = wnd;
        if (data_02121dd8.mtu < n) n = data_02121dd8.mtu;
        if (flag == 0) n &= ~1;
        if (len < n) n = len;
        cur = c->f40;
        cnt += cur - last;
        last = cur;
        if (cnt-- == 0) n = 0;
        if (n == 0) break;
        n = func_020b9d30(data, n, c, 0x18);
        func_020d6df0();
        wnd -= n;
        data += n;
        len -= n;
    }
    return n;
}

#pragma thumb reset
