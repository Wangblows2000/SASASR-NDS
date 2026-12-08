#ifndef W46_STRM_H
#define W46_STRM_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* stream-player entry, 4 entries at data_02127200, size 0x17c */
typedef struct UnkStrm_02127200 {
    u8 pad0[0x118];
    int b0 : 1; /* 0x118 bit0: allocated */
    int b1 : 1; /* bit1 */
    int b2 : 1; /* bit2 */
    u8 pad11c[0x128 - 0x11c];
    s32 n128;   /* 0x128 */
    u8 len;     /* 0x12c */
    u8 pad12d;
    u8 name[6]; /* 0x12e */
    void *buf;  /* 0x134 */
    u32 size;   /* 0x138 */
    u8 pad13c[0x154 - 0x13c];
    struct UnkStrm_02127200 **handle; /* 0x154 */
    s32 prio;   /* 0x158 */
    u8 pad15c[0x178 - 0x15c];
    void (*cb)(struct UnkStrm_02127200 *); /* 0x178 */
} UnkStrm_02127200;

extern UnkStrm_02127200 data_02127200[];

#ifdef __cplusplus
}
#endif

#endif
