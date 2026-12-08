#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 id;
    u16 pad;
} UnkArg_020c959c;

typedef struct {
    u8 pad0[0xc];
    u8 sub[0x34 - 0xc];
    void (*cb)(void *);
    void *arg;
    u8 pad3c[4];
} UnkTask_020c959c;

void func_020c9620(u32 id, u32 mode);
void func_020d8728(UnkTask_020c959c *t);
void func_020d8214(void *s);
void func_020c9480(void *);
void func_020c9448(UnkTask_020c959c *t);
void func_020d8734(UnkTask_020c959c *t, u32 a, u32 b, u32 c);

void func_020c959c(UnkArg_020c959c arg) {
    UnkTask_020c959c t;
    func_020c9620(arg.id, 1);
    func_020d8728(&t);
    func_020d8214(t.sub);
    t.cb = func_020c9480;
    t.arg = &arg;
    func_020c9448(&t);
    func_020d8734(&t, 1, 0, 1);
}

#pragma thumb reset
