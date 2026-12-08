#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

void func_020d439c(u32 v);
s32 func_020deb58(void *a, u32 b, u16 c);
void func_020de624(u32 a);
void func_020d30e4(void);

s32 func_020d3fbc(void) {
    s32 r;
    *(u16 *)(data_021295f0.work + 0x528) = 0;
    *(u16 *)(data_021295f0.work + 0x52a) = 0;
    *(u16 *)(data_021295f0.work + 0x526) = 0;
    *(u16 *)(data_021295f0.work + 0x548) = 0;
    func_020d439c(0x1e);
    if (*(u32 *)(data_021295f0.p10 + 0x1320) == 0) {
        do {
            r = func_020deb58(data_021295f0.p4, *(u32 *)(data_021295f0.work + 0x508), data_021295f0.h0);
        } while (r == 4);
        if (r != 2) {
            return 8;
        }
        func_020de624(*(u32 *)(data_021295f0.work + 0x508));
        data_021295f0.work[0x50d] = 1;
        return 0;
    }
    func_020de624(*(u32 *)(data_021295f0.work + 0x508));
    data_021295f0.work[0x50d] = 1;
    func_020d30e4();
    return 0;
}

#pragma thumb reset
