#include <nitro/types.h>

#pragma thumb on

extern void *data_021203ac;
extern void func_020d9f3c(void);
extern void func_020da1dc(s32 a);
extern BOOL func_020da208(s32 a);
extern void func_0208d650(void *p);

void func_0208d6f8(void) {
    do {
        func_020d9f3c();
        func_020da1dc(4);
    } while (func_020da208(4));
    func_0208d650(&data_021203ac);
}

#pragma thumb reset
