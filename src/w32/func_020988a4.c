#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

void func_020b0c78(void *p, u8 id);

void func_020988a4(s32 type, void *p) {
    s32 i;
    switch (type) {
    case 0:
        func_020b0c78(p, 8);
        func_020b0c78(p, 10);
        func_020b0c78(p, 0x32);
        func_020b0c78(p, 0x33);
        func_020b0c78(p, 0x34);
        func_020b0c78(p, 0x35);
        func_020b0c78(p, 0x36);
        func_020b0c78(p, 0x37);
        func_020b0c78(p, 0x38);
        for (i = 0; i < 0x9a; i++) {
            if (data_0212061c[i].unk0 != 0) {
                func_020b0c78(p, data_0212061c[i].unk0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        break;
    }
}

#pragma thumb reset
