#include <nitro/types.h>

#pragma thumb on

extern void **data_027e018c;
void *func_02043694(void *heap, u32 size, u32 align, s32 tag);
void func_020d86f4(void);

void *func_02043208(void *self, u32 size, u32 align)
{
    void *p = func_02043694(*data_027e018c, size, align, 0x3c);
    if (p == NULL) {
        func_020d86f4();
    }
    return p;
}

#pragma thumb reset
