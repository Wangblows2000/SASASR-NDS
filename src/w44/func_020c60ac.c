#include <nitro/types.h>
#include <w44/gebuf.h>

#pragma thumb on

extern u32 data_02113a80;

void func_020c6098(void *arg);
void func_020d4fb0(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);
void func_020d4e44(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);

static inline u32 GetCh(void) {
    return data_02113a80 > 3 ? (u32)-1 : data_02113a80;
}

void func_020c60ac(const u32 *src, u32 size) {
    if (size < 0x100 || data_02113a80 == (u32)-1) {
        func_020c6124(*src, src + 1, (size >> 2) - 1);
        return;
    }
    func_020c6050();
    data_02126368.dmaBusy = 1;
    if (data_02126368.useAsync) {
        func_020d4fb0(GetCh(), src, size, func_020c6098, (void *)&data_02126368.dmaBusy);
    } else {
        func_020d4e44(GetCh(), src, size, func_020c6098, (void *)&data_02126368.dmaBusy);
    }
}

#pragma thumb reset
