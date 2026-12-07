#include <w12/sock.h>

#pragma thumb on

void func_020dd504(u32);
void func_020dd0dc(u32, u32);
void func_020dd0e0(u32, u32);
void func_020dd104(u32, u32);
void func_020dd420(u32, u32);

void func_020488a8(u32 a, u32 code, u32 b) {
    switch (code) {
    case 0:
        func_020dd504(a);
        return;
    case 1:
        data_02117860.unk0 = 2;
        if (data_02117860.cb != NULL) {
            data_02117860.cb(0);
        }
        return;
    case 2:
        func_020dd0dc(a, b);
        return;
    case 3:
        func_020dd0e0(a, b);
        return;
    case 4:
        func_020dd104(a, b);
        return;
    case 5:
        data_0211784c = 1;
        func_020dd420(a, b);
        return;
    }
}

#pragma thumb reset
