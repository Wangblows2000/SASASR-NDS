#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

u32 send_tcp(u8 *data, u32 n, W41Pcb *c, s32 flags);
void OS_YieldThread(void);

u32 tcp_write_do(u8 *data, u32 len, W41Pcb *c, s32 flag) {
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
        if (wfailed.mtu < n) n = wfailed.mtu;
        if (flag == 0) n &= ~1;
        if (len < n) n = len;
        cur = c->f40;
        cnt += cur - last;
        last = cur;
        if (cnt-- == 0) n = 0;
        if (n == 0) break;
        n = send_tcp(data, n, c, 0x18);
        OS_YieldThread();
        wnd -= n;
        data += n;
        len -= n;
    }
    return n;
}

#pragma thumb reset
