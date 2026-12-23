#include <nitro/types.h>
void MATHi_CRC8Update(void *a, u8 *r, void *b, void *c);
#pragma thumb on
u8 MATH_CalcCRC8(void *a, void *b, void *c) {
    u8 r = 0;
    MATHi_CRC8Update(a, &r, b, c);
    return r;
}
#pragma thumb reset
