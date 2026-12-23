#ifndef W28_H
#define W28_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */
typedef struct {
    u8 pad0[0x8];
    void *f8;           /* 0x08 */
    u8 padc[0x14 - 0xc];
    void *f14;          /* 0x14 window */
    u32 *f18[5];        /* 0x18 oam */
    u32 *f2c;           /* 0x2c */
    u32 *f30;           /* 0x30 */
    u32 f34;            /* 0x34 */
    u32 f38;            /* 0x38 */
    u8 pad3c[0x43 - 0x3c];
    u8 f43;             /* 0x43 */
    u8 f44;             /* 0x44 */
} UnkSub_0212030c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;             /* 0x04 scroll position */
    u8 pad6[2];
    UnkSub_0212030c *f8; /* 0x08 */
} UnkObj_0212030c;

extern UnkObj_0212030c sState_util_setting_list;

s32 FX_DivS32(s32 a, s32 b); /* a / b */
s32 FX_ModS32(s32 a, s32 b); /* a % b */

#ifdef __cplusplus
}
#endif
#endif
