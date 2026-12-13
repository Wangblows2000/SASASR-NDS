#include <nitro/types.h>

extern u32 data_0212c284;
extern struct {
    u8 _0[6];
    u16 f6;
} data_0212c280;

void CpuSet(const void *src, void *dst, u32 ctrl);
u16 func_020d6784(void);

#pragma thumb on
void func_020dff00(void) {
    u32 zero = 0;

    CpuSet(&zero, &data_0212c284, 0x05000001);
    data_0212c280.f6 = func_020d6784();
}
#pragma thumb reset
