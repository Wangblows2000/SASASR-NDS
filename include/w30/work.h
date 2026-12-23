#ifndef W30_WORK_H
#define W30_WORK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* work area pointed to by sWork_mov_parent (set by DWCi_MOV_ParentInit) */
typedef struct UnkWork_02120388 {
    u8 pad0[0x204];
    u32 f204;           /* 0x204 */
    u8 pad208[0x648 - 0x208];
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
    u8 padaad[0xab4 - 0xaad];
    u32 fab4[5];        /* 0xab4 */
    u32 fac8;           /* 0xac8 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
} UnkWork_02120388;

extern UnkWork_02120388 *sWork_mov_parent;

#ifdef __cplusplus
}
#endif
#endif
