#include <nitro/types.h>

extern BOOL data_0212997c;
u32 func_020d76e8(u32 ch);
u32 func_020d7788(u32 ch);
void func_020d77fc(u32 ch, u32 v);
void func_020d7808(u32 ch, u32 v);

#pragma thumb on

void func_020d75f0(void) {
    if (data_0212997c) {
        return;
    }
    data_0212997c = TRUE;
    func_020d77fc(0, func_020d76e8(0));
    func_020d7808(0, func_020d7788(0));
    func_020d7808(2, 0);
    func_020d77fc(2, 0);
    func_020d77fc(3, func_020d76e8(3));
    func_020d7808(3, func_020d7788(3));
    func_020d77fc(4, func_020d76e8(4));
    func_020d7808(4, func_020d7788(4));
    func_020d77fc(5, func_020d76e8(5));
    func_020d7808(5, func_020d7788(5));
    func_020d77fc(6, func_020d76e8(6));
    func_020d7808(6, func_020d7788(6));
}

#pragma thumb reset
