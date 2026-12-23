#include <nitro/types.h>
#pragma thumb on
BOOL MBi_IsMultiBootParent(u8 *p) {
    if (*(u16 *)(p + 0x40) != 1 || !(p[0x4b] & 2))
        return FALSE;
    return TRUE;
}
#pragma thumb reset
