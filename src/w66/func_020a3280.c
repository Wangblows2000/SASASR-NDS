#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
extern char data_0210ff8c[];
extern char data_0210ff9c[];
extern char data_0210ffa8[];
extern char data_0210ffb4[];
extern char data_0210ffc4[];
extern char data_0210ffd0[];

void func_020abe88(void *p, const char *msg);
void func_020abc04(char *dst, const char *src, u32 n);
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);

int func_020a3280(u8 **p, u32 a1, const char *path) {
    char buf[0x401];
    u8 *o;
    int i;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        func_020abe88(p, data_0210ff5c);
        return 2;
    }
    if (path == 0) {
        func_020abe88(p, data_0210ff8c);
        return 2;
    }
    func_020abc04(buf, path, 0x401);
    for (i = 0; buf[i] != 0; i++) {
        if (buf[i] == '\\')
            buf[i] = '/';
    }
    func_020a57e0(p, o + 0x210, data_0210ff9c);
    func_020a57e0(p, o + 0x210, data_0210ffa8);
    func_020a57fc(p, o + 0x210, *(u32 *)(o + 0x198));
    func_020a57e0(p, o + 0x210, data_0210ffb4);
    func_020a57fc(p, o + 0x210, a1);
    func_020a57e0(p, o + 0x210, data_0210ffc4);
    func_020a57e0(p, o + 0x210, buf);
    func_020a57e0(p, o + 0x210, data_0210ffd0);
    return 0;
}

#pragma thumb reset
