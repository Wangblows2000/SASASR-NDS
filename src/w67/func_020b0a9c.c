#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 sock;
    u8 pad04[0x98];
    void (*f9c)(s32, const char *, void *);
    u8 pada0[0xc];
    u32 fac;
    u32 fb0;
    s32 fb4;
    s32 fb8;
    u8 padbc[0x50];
    void *f10c;
} UnkStruct_020b0a9c;

extern char data_02112a5c[];
extern char data_02112a70[];
extern char data_02112ab0[];

u32 func_0209c198(void);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_020b1c98(UnkStruct_020b0a9c *c, s32 mode);
void func_020b1c1c(UnkStruct_020b0a9c *c);

void func_020b0a9c(UnkStruct_020b0a9c *c) {
    u32 now = func_0209c198();

    if (c->sock == -1) {
        func_0209c578(3, 0, 2, data_02112a5c);
        return;
    }
    if (c->fb8 > 0 && now - c->fac > 10000) {
        if (c->fb8 >= 4) {
            func_0209c578(3, 0, 1, data_02112a70);
            c->fb8 = 0;
            c->f9c(5, data_02112ab0, c->f10c);
            return;
        }
        func_020b1c98(c, 3);
        c->fb8++;
    } else if (c->fb4 != 0 && now - c->fac > 10000) {
        func_020b1c98(c, 1);
    } else if (now - c->fac > 60000 || c->fac == 0 || now < c->fac) {
        func_020b1c98(c, 0);
    }
    if (func_0209c198() - c->fb0 > 20000) {
        func_020b1c1c(c);
    }
}

#pragma thumb reset
