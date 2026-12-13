#include <nitro/types.h>

typedef struct UnkMsg_020de16c {
    u16 cmd;
    u16 pad;
    u32 args[1];
} UnkMsg_020de16c;

extern u8 data_0212b760[];
UnkMsg_020de16c *func_020de124(void);
void func_020d7510(void *p, u32 size);
s32 func_020d88dc(u32 tag, void *msg, u32 c);
void func_020d712c(void *q, void *msg, u32 block);

#pragma thumb on

s32 func_020de16c(u16 cmd, u16 n, ...) {
    UnkMsg_020de16c *m = func_020de124();
    char *ap;
    int i;
    s32 r;
    s32 ret;
    if (m == NULL) {
        return 8;
    }
    m->cmd = cmd;
    ap = (char *)(((u32)&n & ~3) + 4);
    for (i = 0; i < n; i++) {
        m->args[i] = *(u32 *)((ap += 4) - 4);
    }
    func_020d7510(m, 0x100);
    r = func_020d88dc(10, m, 0);
    func_020d712c(data_0212b760, m, 1);
    ret = 8;
    if (r >= 0) {
        ret = 2;
    }
    return ret;
}

#pragma thumb reset
