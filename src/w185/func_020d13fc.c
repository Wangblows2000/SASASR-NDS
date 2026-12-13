#include <nitro/types.h>
extern u8 *data_02129600;
#pragma thumb on
void func_020d13fc(void *a, void *b, void *c) {
    void (*cb)(void *, void *, void *) = *(void (**)(void *, void *, void *))(data_02129600 + 0x14e4);
    if (cb)
        cb(a, b, c);
}
#pragma thumb reset
