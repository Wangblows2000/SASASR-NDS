/* w14: ARM9 hardware divider access (registers 0x04000280..0x040002ac). */
#ifndef W14_HWDIV_H
#define W14_HWDIV_H

#include <nitro/types.h>

#define W14_DIVCNT   (*(volatile u16 *)0x04000280)
#define W14_NUMER32  (*(volatile u32 *)0x04000290)
#define W14_NUMER64  (*(volatile u64 *)0x04000290)
#define W14_DENOM64  (*(volatile u64 *)0x04000298)
#define W14_RESULT32 (*(s32 *)0x040002a0)
#define W14_RESULT64 (*(u64 *)0x040002a0)
#define W14_REM32    (*(volatile u32 *)0x040002a8)
#define W14_DIV_BUSY 0x8000

static inline void HwDivWait_w14(void)
{
    while (W14_DIVCNT & W14_DIV_BUSY) {
    }
}

static inline void HwDiv32_w14(u32 n, u32 d)
{
    W14_DIVCNT = 0;
    W14_NUMER32 = n;
    W14_DENOM64 = d;
}

static inline void HwDiv64_w14(u64 n, u32 d)
{
    W14_DIVCNT = 1;
    W14_NUMER64 = n;
    W14_DENOM64 = d;
}

static inline s32 HwDivResult32_w14(void)
{
    HwDivWait_w14();
    return W14_RESULT32;
}

static inline u64 HwDivResult64_w14(void)
{
    HwDivWait_w14();
    return W14_RESULT64;
}

static inline u32 HwDivRem32_w14(void)
{
    HwDivWait_w14();
    return W14_REM32;
}

#endif
