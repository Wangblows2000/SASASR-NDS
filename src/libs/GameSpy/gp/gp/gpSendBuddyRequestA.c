#include <nitro/types.h>

#pragma thumb on

extern char data_0210ff5c[];
extern char data_0210ff8c[];
extern char data_0210ff9c[];
extern char data_0210ffa8[];
extern char data_0210ffb4[];
extern char data_0210ffc4[];
extern char data_0210ffd0[];

void gpiSetErrorString(void *p, const char *msg);
void strzcpy(char *dst, const char *src, u32 n);
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);

int gpSendBuddyRequestA(u8 **p, u32 a1, const char *path) {
    char buf[0x401];
    u8 *o;
    int i;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0)
        return 0;
    if (*(u32 *)(o + 0x1f4) == 4) {
        gpiSetErrorString(p, data_0210ff5c);
        return 2;
    }
    if (path == 0) {
        gpiSetErrorString(p, data_0210ff8c);
        return 2;
    }
    strzcpy(buf, path, 0x401);
    for (i = 0; buf[i] != 0; i++) {
        if (buf[i] == '\\')
            buf[i] = '/';
    }
    gpiAppendStringToBuffer(p, o + 0x210, data_0210ff9c);
    gpiAppendStringToBuffer(p, o + 0x210, data_0210ffa8);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer(p, o + 0x210, data_0210ffb4);
    gpiAppendIntToBuffer(p, o + 0x210, a1);
    gpiAppendStringToBuffer(p, o + 0x210, data_0210ffc4);
    gpiAppendStringToBuffer(p, o + 0x210, buf);
    gpiAppendStringToBuffer(p, o + 0x210, data_0210ffd0);
    return 0;
}

#pragma thumb reset
