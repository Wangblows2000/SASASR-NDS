#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_swap.h"

u32 MI_SwapWord(u32 v, u32 *p) {
    u32 old = *p;
    *p = v;
    return old;
}
