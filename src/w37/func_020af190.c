#include <nitro/types.h>

#pragma thumb on

extern s32 data_02121490;
extern char data_02121494[2][0x16];
extern char data_02111724[];
extern char data_0211172c[];
extern char data_02111730[];
char *func_020b8e1c(u32);
int func_020d680c(char *, const char *, ...);

char *func_020af190(u32 addr, u16 port, char *buf) {
    if (buf == NULL) {
        data_02121490 ^= 1;
        buf = data_02121494[data_02121490];
    }
    if (addr != 0) {
        if (port != 0) {
            func_020d680c(buf, data_02111724, func_020b8e1c(addr), port);
        } else {
            func_020d680c(buf, data_0211172c, func_020b8e1c(addr));
        }
    } else if (port != 0) {
        func_020d680c(buf, data_02111730, port);
    } else {
        buf[0] = 0;
    }
    return buf;
}

#pragma thumb reset
