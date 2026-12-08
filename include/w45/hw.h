#ifndef W45_HW_H
#define W45_HW_H
#include <nitro/types.h>

/* ARM9 hardware divider / sqrt unit (0x04000280..0x040002bc). */
#define W45_DIVCNT     (*(volatile u16 *)0x04000280)
#define W45_DIV_RES64  (*(s64 *)0x040002a0)
#define W45_SQRTCNT    (*(volatile u16 *)0x040002b0)
#define W45_SQRT_RES   (*(u32 *)0x040002b4)
#define W45_BUSY       0x8000

#endif
