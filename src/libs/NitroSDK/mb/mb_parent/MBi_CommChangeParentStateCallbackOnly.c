#include <nitro/types.h>
extern u8 *gMBParentWork;
#pragma thumb on
void MBi_CommChangeParentStateCallbackOnly(void *a, void *b, void *c) {
    void (*cb)(void *, void *, void *) = *(void (**)(void *, void *, void *))(gMBParentWork + 0x14e4);
    if (cb)
        cb(a, b, c);
}
#pragma thumb reset
