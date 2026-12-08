#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

BOOL func_020d2c54(void);
void func_020d2cc4(void);
void func_020d2d00(void *a, void *b, u32 c);
void func_020d2df8(void);
void func_020d2e1c(void *a, void *b, u32 c);

void func_020d2bf8(void *a, void *b, u32 c) {
    for (;;) {
        switch (data_0212956c.state) {
        case 0:
        case 1:
            if (!func_020d2c54()) {
                return;
            }
            break;
        case 2:
            func_020d2cc4();
            break;
        case 3:
            func_020d2d00(a, b, c);
            return;
        case 4:
            func_020d2df8();
            break;
        case 5:
            func_020d2e1c(a, b, c);
            return;
        case 6:
            break;
        }
    }
}

#pragma thumb reset
