#include <nitro/types.h>

s32 func_020da5bc(void);
void func_020d8478(u32 cycles);
u32 func_020d83fc(void);
void func_020d4d44(void);
void func_020d871c(void);

#pragma thumb on
void func_020da5e8(void) {
    while (func_020da5bc() != 0) {
        func_020d8478(0x51d23);
    }
    func_020d83fc();
    func_020d4d44();
    for (;;) {
        func_020d871c();
    }
}
#pragma thumb reset
