#ifndef W29_WM374_H
#define W29_WM374_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 f0[0x13b8];
    u16 f13b8;
    u8 f13ba[0x1b90 - 0x13ba];
    u32 f1b90;
    volatile u8 f1b94;
    u8 f1b95;
    u8 f1b96;
} UnkStruct_02120374;

extern UnkStruct_02120374 *sWork_util_usb_search;

#ifdef __cplusplus
}
#endif
#endif
