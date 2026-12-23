#include <nitro/types.h>

#pragma thumb on
void CPSi_char_from_big(u8 *out, const u16 *a, s32 len) {
    out += len - 1;
    while (len > 1) {
        *out-- = *a;
        *out-- = *(volatile const u16 *)a >> 8;
        a++;
        len -= 2;
    }
    if (len > 0)
        *out = *a;
}
#pragma thumb reset
