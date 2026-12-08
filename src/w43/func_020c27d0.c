#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

extern u8 data_021258cc[];
extern u8 data_021251cc[];
void func_020d50b8(u32 val, void *dst, u32 size);
void func_020c1f38(void);

void func_020c27d0(W43Renderer *r) {
    int i;
    data_0212513c.rnd = r;
    data_0212513c.idx = 0;
    *(u16 *)&data_02113a38 = 0xfffe;
    for (i = 0; i < data_0212513c.stackTop; i++) {
        func_020d50b8(-1, data_021258cc + i * 32 + 0x10, 0x10);
    }
    data_0212513c.stackTop = 0;
    data_0212513c.count = 0;
    func_020d50b8(0, data_021251cc, 0x100);
    *(vu32 *)0x04000444 = 0;
    *(vu32 *)0x04000454 = 0;
    func_020c1f38();
}

#pragma thumb reset
