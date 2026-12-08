#ifndef W30_OAMOBJ_H
#define W30_OAMOBJ_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} UnkOam_W30;

typedef struct {
    u8 pad0[8];
    UnkOam_W30 *oam;    /* 0x08 */
    u8 count;           /* 0x0c */
} UnkOamObj_W30;

#ifdef __cplusplus
}
#endif
#endif
