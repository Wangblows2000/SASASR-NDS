#ifndef W34_SHA1_H
#define W34_SHA1_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W34Sha1 {
    u32 h[5];           /* 0x00 */
    u32 lenLow;         /* 0x14 */
    u32 lenHigh;        /* 0x18 */
    s16 idx;            /* 0x1c */
    u8 block[64];       /* 0x1e */
    s32 computed;       /* 0x60 */
    s32 corrupted;      /* 0x64 */
} W34Sha1;

typedef struct W34Rc4 {
    u8 x;
    u8 y;
    u8 s[256];
} W34Rc4;

#ifdef __cplusplus
}
#endif
#endif
