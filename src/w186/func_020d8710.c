#include <nitro/types.h>

u32 func_020d83fc(void);
void func_020d871c(void);

#pragma thumb on
void func_020d8710(void) {
    func_020d83fc();
    for (;;) {
        func_020d871c();
    }
}
#pragma thumb reset
