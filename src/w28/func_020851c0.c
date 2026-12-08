#include <nitro/types.h>
#include <w28/w28.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
} UnkStruct_0208897c;

extern u8 data_020fdaaa[];
UnkStruct_0208897c *func_0208897c(void);
void func_02085138(void);

void func_020851c0(void) {
    UnkStruct_0208897c *s;
    s32 i;
    if ((u8)(data_0212030c.f0 + 0xf5) <= 2) {
        func_02085138();
        return;
    }
    s = func_0208897c();
    i = data_0212030c.f2 + func_020cda5c(data_0212030c.f4, 0x1d);
    switch (i) {
    case 2:
        if (s->ff5 != 0) {
            data_0212030c.f0 = 2;
        } else {
            data_0212030c.f0 = 3;
        }
        break;
    case 6:
        if (s->ff6 != 0) {
            data_0212030c.f0 = 7;
        } else {
            data_0212030c.f0 = 8;
        }
        break;
    default:
        data_0212030c.f0 = data_020fdaaa[i];
        break;
    }
    func_02085138();
}

#pragma thumb reset
