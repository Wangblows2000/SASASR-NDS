#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

void func_020758ec(s32 a, u32 b, s32 c);
void func_020d5074(s32 v, void *dst, u32 size);

void func_02097bd4(void) {
    s32 i;
    for (i = 0; i < 0x9a; i++) {
        if (data_0212061c[i].unk4 != 0) {
            func_020758ec(4, data_0212061c[i].unk4, 0);
        }
    }
    func_020d5074(0, data_0212061c, sizeof(data_0212061c));
}

#pragma thumb reset
