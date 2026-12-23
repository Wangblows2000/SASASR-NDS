#include <nitro/types.h>
void MATHi_CRC16UpdateRev(void *a, u16 *r, void *b, void *c);
#pragma thumb on
u16 MATH_CalcCRC16(void *a, void *b, void *c) {
    u16 r = 0;
    MATHi_CRC16UpdateRev(a, &r, b, c);
    return r;
}
#pragma thumb reset
