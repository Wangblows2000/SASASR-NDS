#include <nitro/types.h>

#pragma thumb on

BOOL func_020d937c(u32 flags);
void func_020c6884(void);
void func_020c70b8(void);
void func_020c83f0(void);
void func_020d94a4(u32 flags);

void func_020c65a8(void) {
    while (func_020d937c(0) != 0) {
    }
    func_020c6884();
    func_020c70b8();
    func_020c83f0();
    func_020d94a4(0);
}

#pragma thumb reset
