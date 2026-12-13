#include <nitro/types.h>
BOOL func_020d6530(void);
void func_01fffd7c(u32 arg);
void func_01fffc9c(void);
void func_01fffc70(void) {
    while (!func_020d6530()) {
    }
    *(vu16 *)0x04000208 = 0;
    func_01fffd7c(0);
    func_01fffc9c();
}
