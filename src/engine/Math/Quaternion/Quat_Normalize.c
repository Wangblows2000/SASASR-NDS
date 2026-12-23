#include <nitro/types.h>

#define REG_DIVCNT      (*(volatile u16 *)0x04000280)
#define REG_DIV_NUMER   (*(volatile s64 *)0x04000290)
#define REG_DIV_DENOM   (*(volatile s64 *)0x04000298)
#define REG_DIV_RESULT  (*(volatile s64 *)0x040002a0)
#define REG_SQRTCNT     (*(volatile u16 *)0x040002b0)
#define REG_SQRT_RESULT (*(s32 *)0x040002b4)
#define REG_SQRT_PARAM  (*(volatile s64 *)0x040002b8)

#pragma thumb on

void Quat_Normalize(s32 *q)
{
    u64 sum;
    s32 root;
    u64 scale;

    sum = (u64)(s64)q[0] * (u64)(s64)q[0];
    sum += (u64)(s64)q[1] * (u64)(s64)q[1];
    sum += (u64)(s64)q[2] * (u64)(s64)q[2];
    sum += (u64)(s64)q[3] * (u64)(s64)q[3];
    REG_DIVCNT = 2;
    REG_DIV_NUMER = 0x0100000000000000LL;
    REG_DIV_DENOM = sum;
    REG_SQRTCNT = 1;
    REG_SQRT_PARAM = sum << 2;
    while (REG_SQRTCNT & 0x8000) {
    }
    root = REG_SQRT_RESULT;
    while (REG_DIVCNT & 0x8000) {
    }
    scale = (u64)REG_DIV_RESULT * (u64)(s64)root;
    q[0] = (s32)((s64)(scale * (u64)(s64)q[0] + 0x100000000000ULL) >> 45);
    q[1] = (s32)((s64)(scale * (u64)(s64)q[1] + 0x100000000000ULL) >> 45);
    q[2] = (s32)((s64)(scale * (u64)(s64)q[2] + 0x100000000000ULL) >> 45);
    q[3] = (s32)((s64)(scale * (u64)(s64)q[3] + 0x100000000000ULL) >> 45);
}

#pragma thumb reset
