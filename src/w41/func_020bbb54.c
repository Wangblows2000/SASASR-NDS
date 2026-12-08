#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

void func_020b974c(u32 ip);
void func_020d6ec8(s32 ms);
u64 func_020d7dd8(void);

BOOL func_020bbb54(void) {
    u32 t;
    func_020b974c(data_02121dd8.ip);
    func_020d6ec8(100);
    func_020b974c(data_02121dd8.ip);
    t = (u32)(func_020d7dd8() >> 16);
    while (data_02121dd8.poll() != 0 && (s32)((u32)(func_020d7dd8() >> 16) - t) < 0x17) {
        if (data_02121dd8.abort != 0) return FALSE;
        func_020d6ec8(100);
    }
    return TRUE;
}

#pragma thumb reset
