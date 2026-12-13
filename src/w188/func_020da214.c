#include <nitro/types.h>

extern volatile u32 data_0212b70c;
extern volatile u32 data_02113d0c;
u32 func_020d8460(void);
u32 func_020d8454(void);
void func_020d8944(void);

#define REG_IME_020da214 (*(volatile u16 *)0x04000208)

#pragma thumb on
void func_020da214(void) {
    volatile u32 *cnt = &data_0212b70c;
    while (*cnt != 0) {
        if (((data_02113d0c & 2) && func_020d8460() == 0x12) ||
            ((data_02113d0c & 4) && func_020d8454() == 0x80) ||
            ((data_02113d0c & 8) && REG_IME_020da214 == 0)) {
            func_020d8944();
        }
    }
}
#pragma thumb reset
