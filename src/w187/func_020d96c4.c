#include <nitro/types.h>

void func_020d886c(u32 tag, void (*cb)(void));
BOOL func_020d9748(void);
BOOL func_020d88b8(u32 tag, u32 x);
void func_020d8478(u32 n);
void func_020d96ac(void);

#pragma thumb on
void func_020d96c4(void) {
    func_020d886c(7, func_020d96ac);
    if (!func_020d9748()) {
        return;
    }
    while (!func_020d88b8(7, 1)) {
        func_020d8478(50);
    }
}
#pragma thumb reset
