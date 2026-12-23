#ifndef W16_ARG_H
#define W16_ARG_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* full layout of the menu/option callback argument (cf. include/w15/arg.h) */
typedef struct UnkArg_w16 {
    u8 pad0[4];
    u8 flag;       /* 0x04: set/commit phase */
    u8 pad5[3];
    u8 *bytes;     /* 0x08 */
    s32 *val;      /* 0x0c */
    s32 mode;      /* 0x10: value count */
    u8 f14[4];     /* 0x14: object passed to ScriptVariant_SetInt */
} UnkArg_w16;

/* menu object (1st param) */
typedef struct UnkObj_w16 {
    u8 pad0[0x24];
    s32 state;     /* 0x24 */
} UnkObj_w16;

#ifdef __cplusplus
}
#endif
#endif
