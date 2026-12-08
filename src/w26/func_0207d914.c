#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x; u16 y; } UnkStruct_020fd564;
extern u8 *data_0212027c;
extern UnkStruct_020fd564 data_020fd564[];
void func_0207d77c(int a, int b, int y);
void func_0207d97c(int idx, int pal);

void func_0207d914(int id) {
    int on[2];
    int i;
    on[1] = 0;
    on[0] = 0;
    data_0212027c[0x11d] = id;
    for (i = 0; i < 4; i++) {
        func_0207d77c(id, i, data_020fd564[i * 12].y);
    }
    if (id == 2) {
        on[1] = 1;
    } else if (id == 1) {
        on[0] = 1;
    }
    func_0207d97c(0x2f, on[1]);
    func_0207d97c(0x30, on[0]);
}

#pragma thumb reset
