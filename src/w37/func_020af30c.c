#include <nitro/types.h>

#pragma thumb on

extern s32 data_021214c0[];
extern char data_021214e0[2][0x16];
extern char data_02111738[];
extern char data_02111740[];
extern char data_02111744[];
char *func_020b8e1c(u32);
int func_020d680c(char *, const char *, ...);

char *func_020af30c(u32 addr, u16 port, char *buf) {
    if (buf == NULL) {
        data_021214c0[7] ^= 1;
        buf = data_021214e0[data_021214c0[7]];
    }
    if (addr != 0) {
        if (port != 0) {
            func_020d680c(buf, data_02111738, func_020b8e1c(addr), port);
        } else {
            func_020d680c(buf, data_02111740, func_020b8e1c(addr));
        }
    } else if (port != 0) {
        func_020d680c(buf, data_02111744, port);
    } else {
        buf[0] = 0;
    }
    return buf;
}

#pragma thumb reset
