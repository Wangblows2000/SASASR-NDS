#include <nitro/types.h>
void MATHi_CRC32UpdateRev(void *a, u32 *r, void *b, void *c);
#pragma thumb on
u32 MATH_CalcCRC32(void *a, void *b, void *c) {
    u32 r = ~0;
    MATHi_CRC32UpdateRev(a, &r, b, c);
    return ~r;
}
#pragma thumb reset
