#include <nitro/types.h>

void func_020d7188(void *q, void **out, u32 block);
void func_020d61b4(void *a, void *b);

#pragma thumb on

void func_020dddc4(u8 *p) {
    for (;;) {
        void *msg = NULL;
        func_020d7188(p + 0x20d4, &msg, 1);
        if (msg == NULL) {
            break;
        }
        func_020d61b4(p + 0x58, p + 4);
    }
}

#pragma thumb reset
