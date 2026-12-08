#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

void func_01fff9a8(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void func_020d4d60(u32 ch, u32 mode);
void func_020d4dfc(u32 ch, u32 src, u32 size, u32 mode);
void func_020d4cb8(u32 ch);
void func_020d6418(u32 ch, void (*cb)(void), void *arg);
void func_020d5028(void);

void func_020d4fb0(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg) {
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    while (data_0212967c.busy) {
    }
    data_0212967c.busy = TRUE;
    data_0212967c.ch = ch;
    data_0212967c.cb = cb;
    data_0212967c.arg = arg;
    func_020d4d60(ch, 0x38000000);
    func_020d4dfc(ch, src, size, 0);
    func_020d4cb8(ch);
    func_020d6418(ch, func_020d5028, NULL);
    func_01fff9a8(ch, src, 0x04000400, 0xfc400000 | (size >> 2), 0);
}

#pragma thumb reset
