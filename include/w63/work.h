#ifndef W63_WORK_H
#define W63_WORK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* work area pointed to by sWork_mov_parent (layout compatible with include/w30/work.h) */
typedef struct UnkWork63_02120388 {
    u8 pad0[0x100];
    u8 f100[2][0x44];   /* 0x100 */
    u8 pad188[0x200 - 0x188];
    u16 f200;           /* 0x200 */
    u16 f202;
    u32 f204;           /* 0x204 */
    u32 f208[2];        /* 0x208 */
    u8 pad210[0x648 - 0x210];
    u16 f648;           /* 0x648 */
    u16 f64a;           /* 0x64a */
    u8 f64c[0xa50 - 0x64c];
    u8 fa50[0x40];      /* 0xa50 */
    u8 fa90;            /* 0xa90 */
    u8 fa91;            /* 0xa91 */
    u8 fa92;            /* 0xa92 */
    u8 fa93;            /* 0xa93 */
    u8 pada94[4];
    u32 fa98;           /* 0xa98 */
    u32 fa9c;           /* 0xa9c */
    u8 padaa0[4];
    void *faa4;         /* 0xaa4 */
    u8 padaa8[4];
    u8 faac;            /* 0xaac */
    u8 padaad[3];
    u8 *fab0;           /* 0xab0 */
    u32 fab4[5];        /* 0xab4 */
    u32 fac8;           /* 0xac8 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
} UnkWork63_02120388;

extern UnkWork63_02120388 *sWork_mov_parent;

#ifdef __cplusplus
}
#endif
#endif
