#ifndef W15_ARG_H
#define W15_ARG_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */
typedef struct UnkStruct_w15arg {
    u8 pad0[0xc];
    s32 *val;      /* 0x0c */
    s32 mode;      /* 0x10 */
    u8 f14[4];     /* 0x14: object passed to ScriptVariant_SetInt */
} UnkStruct_w15arg;

#ifdef __cplusplus
}
#endif
#endif
