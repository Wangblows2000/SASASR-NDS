#include <nitro/types.h>

#pragma thumb on

typedef void (*DmaCb_w48)(void *arg);

void func_01fff9a8(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void func_020d4cb8(u32 ch);
void func_020d6418(u32 ch, DmaCb_w48 cb, void *arg);

void func_020d4b6c(u32 ch, u32 dest, u32 src, u32 size, DmaCb_w48 cb, void *arg, BOOL flag) {
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    func_020d4cb8(ch);
    if (cb) {
        func_020d6418(ch, cb, arg);
        if (flag) {
            func_01fff9a8(ch, src, dest, 0xc5000000 | (size >> 2), 0x10);
        } else {
            func_01fff9a8(ch, src, dest, 0x45000000 | (size >> 2), 0x14);
        }
    } else {
        if (flag) {
            func_01fff9a8(ch, src, dest, 0x85000000 | (size >> 2), 0x10);
        } else {
            func_01fff9a8(ch, src, dest, 0x05000000 | (size >> 2), 0x14);
        }
    }
}

#pragma thumb reset
