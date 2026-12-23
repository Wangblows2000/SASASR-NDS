#include <nitro/types.h>
void MBi_CommChangeParentStateCallbackOnly(void *a, u32 b, void *c);
#pragma thumb on
void MBi_CommCallParentError(void *a, u16 v) {
    u16 t = v;
    MBi_CommChangeParentStateCallbackOnly(a, 0xd, &t);
}
#pragma thumb reset
